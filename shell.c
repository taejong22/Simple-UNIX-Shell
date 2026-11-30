#include "my_signal.h"
#include "parser.h"
#include "dispatcher.h"
#include "executor.h"

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include <string.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_CMD_LEN 1024 // 한 줄에 입력받을 명령어의 최대 길이

int main()
{
    // 사용자가 입력한 명령어 전체 문자열
    char buf[MAX_CMD_LEN];
    // 전체 명령어를 분할 문자를 기준으로 나누어진 문자열들의 시작 주소를 저장하는 변수
    char *argv[MAX_ARGS];
    // 전체 명령어에 포함된 문자열의 수
    int narg;

    // 부모 쉘, 후경 프로세스 시그널 보호
    // 아래 3개 시그널만 사용자 입력으로 발생하므로 3개만 무시하도록 설정
    set_sigaction(SIGINT, SIG_IGN);
    set_sigaction(SIGQUIT, SIG_IGN);
    set_sigaction(SIGTSTP, SIG_IGN);

    // 사용자로부터 지속적으로 명렁어를 입력받기 위해 무한루프
    while (true)
    {
        // 회수하지 못 한 프로세스 회수
        while (waitpid(-1, NULL, WNOHANG) > 0)
        {
        }

        printf("shell> ");
        fflush(stdout);

        // 사용자가 명령어 입력
        if (fgets(buf, sizeof(buf), stdin) == NULL)
        {
            break;
        }

        trimEnd(buf);

        size_t len = strlen(buf);
        bool background = len > 0 && buf[len - 1] == '&'; // 백그라운드 실행 여부 판단을 위한 변수

        // 백그라운드 실행인 경우 명령어에서 & 제거
        if (background)
        {
            buf[len - 1] = '\0';
        }

        // 명령어 파싱
        narg = getargs(buf, argv);

        // 빈 명령어 입력 처리
        if (narg == 0)
        {
            continue;
        }

        if (narg < 0)
        {
            fprintf(stderr, "매개변수가 너무 많습니다.\n");
            continue;
        }

        Command parsed_commands[MAX_COMMANDS] = {0};
        int command_count = parseCommands(narg, argv, parsed_commands);

        if (command_count < 0)
        {
            fprintf(stderr, "유효하지 않은 명령어입니다.\n");
            continue;
        }

        const CommandEntry *command = findCommand(parsed_commands[0].argv[0]);

        // --------------------------------
        // 전경 내부 명령어 처리
        // --------------------------------
        if (command_count == 1 && !background && command != NULL && command->requires_parent)
        {
            if (command->type == EXIT)
            {
                return 0;
            }

            command->handler(parsed_commands[0].argc, parsed_commands[0].argv);
            continue;
        }

        // --------------------------------
        // 외부 및 후경 명령어 처리
        // --------------------------------
        if (executeCommands(parsed_commands, command_count, background) < 0)
        {
            fprintf(stderr, "명령어 실행에 실패했습니다.\n");
        }
    }
    return 0;
}