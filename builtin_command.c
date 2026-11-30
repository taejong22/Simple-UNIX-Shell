#include "builtin_command.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// cd: 작업 디렉터리 변경
int cmd_cd(int argc, char *argv[])
{
    const char *path;

    if (argc > 2 || (argc == 2 && argv[1][0] == '-'))
    {
        fprintf(stderr, "Usage: cd [directory]\n");
        return 1;
    } // 인자 개수 및 옵션 확인

    if (argc == 1)
    {
        path = getenv("HOME"); // 경로가 없으면 홈 디렉터리 사용
        if (path == NULL || path[0] == '\0')
        {
            fprintf(stderr, "cd: HOME not set\n");
            return 1;
        }
    }
    else
    {
        path = argv[1];
    }

    if (chdir(path) < 0)
    {
        perror("cd");
        return 1;
    } // 지정한 디렉터리로 이동
    return 0;
}