#include "executor.h"
#include "dispatcher.h"
#include "my_signal.h"

#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>
#include <fcntl.h>
#include <errno.h>

static int applyRedirection(const Command *command)
{
    // 입력 재지향
    if (command->input_file != NULL)
    {
        int oldfd = open(command->input_file, O_RDONLY);

        if (oldfd < 0)
        {
            perror("파일 디스크립터를 열지 못했습니다.");
            return -1;
        }

        if (dup2(oldfd, STDIN_FILENO) < 0)
        {
            perror("파일 디스크립터 연결 대상 변경에 실패했습니다.");

            if (close(oldfd) < 0)
            {
                perror("파일 디스크립터 닫기 실패");
            }

            return -1;
        }

        if (oldfd != STDIN_FILENO)
        {
            if (close(oldfd) < 0)
            {
                perror("파일 디스크립터 닫기 실패");
                return -1;
            }
        }
    }

    // 출력 재지향
    if (command->output_file != NULL)
    {
        int oldfd = open(command->output_file, O_WRONLY | O_CREAT | O_TRUNC, 0666);

        if (oldfd < 0)
        {
            perror("파일 디스크립터를 열지 못했습니다.");
            return -1;
        }

        if (dup2(oldfd, STDOUT_FILENO) < 0)
        {
            perror("파일 디스크립터 연결 대상 변경에 실패했습니다.");

            if (close(oldfd) < 0)
            {
                perror("파일 디스크립터 닫기 실패");
            }

            return -1;
        }

        if (oldfd != STDOUT_FILENO)
        {
            if (close(oldfd) < 0)
            {
                perror("파일 디스크립터 닫기 실패");
                return -1;
            }
        }
    }

    return 0;
}

int executeCommands(Command *commands, int command_count, bool background)
{
    int pipes[MAX_COMMANDS - 1][2];
    int pipe_count = command_count - 1;

    for (int i = 0; i < pipe_count; i++)
    {
        if (pipe(pipes[i]) < 0)
        {
            perror("파이프 생성에 실패했습니다.");

            // 이미 생성된 파이프 정리
            for (int j = 0; j < i; j++)
            {
                close(pipes[j][0]);
                close(pipes[j][1]);
            }

            return -1;
        }
    }

    pid_t pids[MAX_COMMANDS];
    int created_count = 0;
    fflush(NULL);

    // --------------------------------
    // 내부 및 후경 명령어 처리
    // --------------------------------
    for (int i = 0; i < command_count; i++)
    {
        const CommandEntry *command = findCommand(commands[i].argv[0]);

        /** 자식 프로세스 생성
         * execvp는 일반적인 함수와 달리 성공 시 호출한 위치로 돌아오지 않음
         * 따라서 부모 쉘의 프로그램 이미지를 유지하면서 외부 프로그램을 실행하기 위해 자식 프로세스가 필요함
         */
        pid_t pid = fork();

        /**
         * Current Process = Child
         * 명령어 실행
         */
        if (pid == 0)
        {
            // 시그널 처리
            if (!background)
            {
                // Ctrl + C (프로세스 종료)
                set_sigaction(SIGINT, signal_action);
                // Ctrl + Z (SIGQUIT. 원래는 Ctrl + \(백슬래시)지만 과제 요구사항에 따라 시그널 핸들러 구현)
                set_sigaction(SIGTSTP, signal_action);
            }
            // 이전 명령어가 존재하는 경우
            if (i > 0)
            {
                if (dup2(pipes[i - 1][0], STDIN_FILENO) < 0)
                {
                    perror("pipe input failed");
                    _exit(1);
                }
            }

            // 다음 명령어가 존재하는 경우
            if (i < command_count - 1)
            {
                if (dup2(pipes[i][1], STDOUT_FILENO) < 0)
                {
                    perror("pipe output failed");
                    _exit(1);
                }
            }

            // 모든 원본 파이프 FD 닫기
            for (int j = 0; j < pipe_count; j++)
            {
                close(pipes[j][0]);
                close(pipes[j][1]);
            }

            // 파일 재지향 처리
            if (applyRedirection(&commands[i]) < 0)
            {
                _exit(1);
            }

            // 후경 내부 명령어 실행
            // 자식 프로세스에서 실행하므로 부모 쉘의 상태에는 영향이 없음
            if (command != NULL && command->type == EXIT)
            {
                _exit(0);
            }

            // 외부 명령어 실행
            if (command != NULL)
            {
                int result = command->handler(commands[i].argc, commands[i].argv);
                fflush(NULL);
                _exit(result);
            }

            // 구현하지 않은 명령어 실행
            execvp(commands[i].argv[0], commands[i].argv);
            perror("execvp failed");
            _exit(1);
        }

        /**
         * Current Process : Parent
         *
         * 생성된 자식 프로세스의 PID 저장
         */
        else if (pid > 0)
        {
            pids[created_count++] = pid;
        }

        /**
         * fork()가 -1을 반환한 경우
         * 프로세스 생성 실패 처리
         */
        else
        {
            perror("fork failed");
            break;
        }
    }

    // 부모 프로세스의 파이프 fd 정리
    for (int j = 0; j < pipe_count; j++)
    {
        close(pipes[j][0]);
        close(pipes[j][1]);
    }

    // 전경 프로세스 종료 대기
    if (!background)
    {
        for (int i = 0; i < created_count; i++)
        {
            while (waitpid(pids[i], NULL, 0) < 0)
            {
                if (errno != EINTR)
                {
                    perror("waitpid failed");
                    break;
                }
            }
        }
    }

    return created_count == command_count ? 0 : -1;
}