#include "parser.h"

#include <stddef.h>
#include <stdbool.h>
#include <string.h>

/* 파일 재지향, 파이프 문자 */
static char *input_operator = "<";
static char *output_operator = ">";
static char *pipe_operator = "|";

int getargs(char *cmd, char **argv)
{
    int narg = 0; // 현재까지 발견한 인자 개수, 다음 인자를 저장할 인덱스

    /**
     * 원본 문자열의 끝까지 순회
     *
     * 값 복사가 아닌, 각 인자의 시작 주소를 argv에 저장
     * 따라서 다음 loop에서 분할 기준 문자를 null 문자로 치환하였을 때
     * argv가 참조하는 문자열에도 반영됨
     */
    while (*cmd)
    {
        /* 공백 혹은 tap 문자를 기준으로 분할 */
        if (*cmd == ' ' || *cmd == '\t' || *cmd == '\n')
        {
            // 구분 문자를 null 문자로 치환하여 개별 문자열을 종료
            *cmd++ = '\0';
            continue;
        }

        // NULL 저장 공간을 제외한 최대 토큰 개수 검사
        if (narg >= MAX_ARGS - 1)
        {
            return -1;
        }

        // 파일 재지향 혹은 파이프 문자인 경우
        if (*cmd == '<')
        {
            argv[narg++] = input_operator;
            *cmd++ = '\0';
            continue;
        }

        else if (*cmd == '>')
        {
            argv[narg++] = output_operator;
            *cmd++ = '\0';
            continue;
        }

        else if (*cmd == '|')
        {
            argv[narg++] = pipe_operator;
            *cmd++ = '\0';
            continue;
        }

        // 새로운 인자를 발견한 경우
        // 인자의 시작 주소(현재 cmd에 저장된 주소)를 argv에 저장하고 각 인덱스, 포인터 증가
        argv[narg++] = cmd++;

        // 현재 인자의 끝에 도달할 때까지 포인터 이동
        while (*cmd != '\0' && *cmd != ' ' && *cmd != '\t' && *cmd != '\n' && *cmd != '<' && *cmd != '>' && *cmd != '|')
        {
            cmd++;
        }
    }

    // argv 포인터 배열의 끝을 NULL로 표시
    argv[narg] = NULL;

    return narg;
}

void trimEnd(char *cmd)
{
    size_t len = strlen(cmd);

    // 마지막 문자가 공백, 탭, 줄바꿈인 경우 null 문자로 치환
    // 치환 대상이 아닌 문자가 나올 때까지 반복
    while (len > 0 && (cmd[len - 1] == ' ' || cmd[len - 1] == '\t' || cmd[len - 1] == '\n'))
    {
        cmd[--len] = '\0';
    }
}

bool isOperator(const char *token)
{
    // <, >, | = true 외에는 false
    return !strcmp(token, input_operator) || !strcmp(token, output_operator) || !strcmp(token, pipe_operator);
}

int parseCommands(int narg, char **argv, Command *commands)
{
    // 처리할 명령어가 없는 경우
    if (narg == 0)
        return -1;

    int command_index = 0;

    for (int i = 0; i < narg; i++)
    {
        // 마지막 문자가 쉘 연산자이거나 다음 문자도 쉘 연산자인 경우 -1 반환
        if (isOperator(argv[i]))
        {
            if ((i + 1 >= narg) || isOperator(argv[i + 1]))
            {
                return -1;
            }
        }
        // 현재 토큰이 입력 재지향 연산자인 경우
        if (!strcmp(argv[i], input_operator))
        {
            commands[command_index].input_file = argv[++i];
        }

        // 현재 토큰이 출력 재지향 연산자인 경우
        else if (!strcmp(argv[i], output_operator))
        {
            commands[command_index].output_file = argv[++i];
        }
        // 현재 토큰이 파이프 연산자인 경우
        else if (!strcmp(argv[i], pipe_operator))
        {
            // 최대 명령어 개수를 초과한 경우
            if (command_index + 1 >= MAX_COMMANDS)
            {
                return -1;
            }

            // 파이프 앞에 명령어가 없는 경우
            if (commands[command_index].argc == 0)
            {
                return -1;
            }

            commands[command_index].argv[commands[command_index].argc] = NULL;
            command_index++;
        }

        // 일반 명령어 혹은 매개변수인 경우
        else
        {
            // NULL 저장 공간을 제외한 최대 토큰 개수 검사
            if (commands[command_index].argc >= MAX_ARGS - 1)
            {
                return -1;
            }
            commands[command_index].argv[commands[command_index].argc] = argv[i];
            commands[command_index].argc++;
        }
    }

    // 마지막 명령어가 비어있는 경우
    if (commands[command_index].argc == 0)
    {
        return -1;
    }

    commands[command_index].argv[commands[command_index].argc] = NULL;
    return command_index + 1;
}