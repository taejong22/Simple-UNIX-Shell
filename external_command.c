#include "external_command.h"

#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <dirent.h>
#include <sys/stat.h>
#include <limits.h>
#include <pwd.h>

#define BUF_SIZE 1024 // 버퍼 크기

int cmd_cp(int argc, char *argv[])
{
    char buf[BUF_SIZE];
    ssize_t bytes;

    if (argc != 3)
    {
        fprintf(stderr, "Usage: cp <source> <destination>\n");
        return 1;
    } // 인자 개수 확인 (cp <원본파일> <대상파일>)

    int src = open(argv[1], O_RDONLY); // 원본 파일 열기
    if (src < 0)
    {
        perror("cp");
        return 1;
    } // 파일 없으면 에러 출력

    // 대상 파일을 쓰기 전용으로 열기
    // 없으면 생성, 있으면 기존 내용 삭제
    int dest = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (dest < 0)
    {
        perror("cp");
        close(src); // 원본 파일 닫기
        return 1;
    }

    while ((bytes = read(src, buf, sizeof(buf))) > 0)
    {
        write(dest, buf, bytes);
    } // 원본 파일 끝에 도달할 때까지 1024바이트씩 반복해서 읽고 씀

    if (bytes < 0)
    {
        perror("cp");
        close(src);
        close(dest);
        return 1;
    } // read() 오류 발생 출력

    close(src);
    close(dest);
    return 0;
}

int cmd_rm(int argc, char *argv[])
{
    if (argc != 2)
    {
        fprintf(stderr, "Usage: rm <file>\n");
        return 1;
    } // 인자 개수 확인 (rm <파일>)

    if (unlink(argv[1]) < 0)
    {
        perror("rm");
        return 1;
    }

    return 0;
}

int cmd_mv(int argc, char *argv[])
{
    if (argc != 3)
    {
        fprintf(stderr, "Usage: mv <source> <destination>\n");
        return 1;
    } // 인자 개수 확인 (mv <원본경로> <대상경로>)

    if (rename(argv[1], argv[2]) < 0)
    {
        perror("mv");
        return 1;
    } // rename() 시스템 콜로 수행

    return 0;
}

int cmd_cat(int argc, char *argv[])
{
    // 파일 인자 없음 ->  기본값으로 표준 입력 사용
    int fd = STDIN_FILENO;
    char buf[BUF_SIZE];
    ssize_t bytes;

    if (argc > 2)
    {
        fprintf(stderr, "Usage: cat [file]\n");
        return 1;
    } // 인자 개수 확인 (cat <파일>)

    if (argc == 2)
    {
        fd = open(argv[1], O_RDONLY);

        if (fd < 0)
        {
            perror("cat");
            return 1;
        }
    } // 파일명이 인자로 들어온 경우 -> 해당 파일을 읽기 전용으로 열기

    while ((bytes = read(fd, buf, sizeof(buf))) > 0)
    {
        write(STDOUT_FILENO, buf, bytes);
    } // 파일에서 데이터를 읽어 표준 출력(1번 fd)으로 출력

    if (bytes < 0)
    {
        perror("cat");
        if (argc == 2)
        {
            close(fd);
        }
        return 1;
    } // 파일 읽기 오류 확인

    if (argc == 2)
    {
        close(fd);
    } // 직접 열었던 파일만 닫기

    return 0;
}

int cmd_grep(int argc, char *argv[])
{
    // 파일 인자 없으면 표준입력에서 검색
    FILE *fp = stdin;
    char buf[BUF_SIZE];

    if (argc < 2 || argc > 3)
    {
        fprintf(stderr, "Usage: grep <pattern> [file]\n");
        return 1;
    } // 인자 개수 확인 (최소 명령어와 찾을 패턴 2개 필요함)

    if (argc == 3)
    {
        fp = fopen(argv[2], "r");
        if (fp == NULL)
        {
            perror("grep");
            return 1;
        }
    } // 파일 입력되면 해당 파일 열기

    while (fgets(buf, sizeof(buf), fp) != NULL)
    {
        if (strstr(buf, argv[1]) != NULL)
        {
            printf("%s", buf);
        } // 현재 줄 안에 찾는 문자열이 포함되어 있는지 확인
    } // 파일 끝까지 한 줄씩 읽으면서 검색

    if (ferror(fp))
    {
        perror("grep");
        if (argc == 3)
        {
            fclose(fp);
        }
        return 1;
    } // 파일 읽기 오류 출력

    if (argc == 3)
    {
        fclose(fp);
    }

    return 0;
}

int cmd_ls(int argc, char *argv[])
{
    DIR *dir;
    struct dirent *entry;
    const char *path = "."; // 기본값은 현재 디렉터리

    if (argc > 2 || (argc == 2 && argv[1][0] == '-'))
    {
        fprintf(stderr, "Usage: ls [directory]\n");
        return 1;
    } // 인자 개수 및 옵션 확인

    if (argc == 2)
    {
        path = argv[1];
    } // 디렉터리 경로가 입력된 경우

    dir = opendir(path);
    if (dir == NULL)
    {
        perror("ls");
        return 1;
    } // 디렉터리 열기 및 오류 확인

    while (1)
    {
        errno = 0;
        entry = readdir(dir);
        if (entry == NULL)
        {
            if (errno != 0)
            {
                perror("ls");
                closedir(dir);
                return 1;
            } // 디렉터리 읽기 오류 확인
            break; // 모든 항목을 읽은 경우
        }
        if (entry->d_name[0] != '.')
        {
            printf("%s\n", entry->d_name);
        } // 숨김 파일을 제외하고 이름 출력
    }

    if (closedir(dir) < 0)
    {
        perror("ls");
        return 1;
    } // 열린 디렉터리 닫기
    return 0;
}

int cmd_pwd(int argc, char *argv[])
{
    char path[4096];
    (void)argv; // 사용하지 않는 매개변수

    if (argc != 1)
    {
        fprintf(stderr, "Usage: pwd\n");
        return 1;
    } // 인자 개수 확인

    if (getcwd(path, sizeof(path)) == NULL)
    {
        perror("pwd");
        return 1;
    } // 현재 작업 디렉터리의 절대 경로 가져오기

    printf("%s\n", path);
    return 0;
}
int cmd_mkdir(int argc, char *argv[])
{
    if (argc != 2 || argv[1][0] == '-')
    {
        fprintf(stderr, "Usage: mkdir <directory>\n");
        return 1;
    } // 인자 개수 및 옵션 확인

    if (mkdir(argv[1], 0777) < 0)
    {
        perror("mkdir");
        return 1;
    } // 디렉터리 생성 (실제 권한에는 umask 적용)
    return 0;
}

int cmd_rmdir(int argc, char *argv[])
{
    if (argc != 2 || argv[1][0] == '-')
    {
        fprintf(stderr, "Usage: rmdir <directory>\n");
        return 1;
    } // 인자 개수 및 옵션 확인

    if (rmdir(argv[1]) < 0)
    {
        perror("rmdir");
        return 1;
    } // 비어 있는 디렉터리 삭제
    return 0;
}

int cmd_ln(int argc, char *argv[])
{
    if (argc != 3 || argv[1][0] == '-' || argv[2][0] == '-')
    {
        fprintf(stderr, "Usage: ln <source> <destination>\n");
        return 1;
    } // 인자 개수 및 옵션 확인

    if (link(argv[1], argv[2]) < 0)
    {
        perror("ln");
        return 1;
    } // 원본 파일과 동일한 inode를 참조하는 하드 링크 생성
    return 0;
}

int cmd_clear(int argc, char *argv[])
{
    printf("\033[2J\033[H");

    return 0;
}

int cmd_echo(int argc, char *argv[])
{
    for (int i = 1; i < argc; i++)
    {
        printf("%s", argv[i]);
        if (i < argc - 1)
        {
            printf(" ");
        }
    }
    printf("\n");
    return 0;
}

int cmd_sleep(int argc, char* argv[])
{
    if (argc != 2)
    {
        fprintf(stderr, "Usage: sleep <seconds>\n");
        return 1;
    } // 인자 개수 확인

    char* end;
    errno = 0;
    
    // 문자열을 정수로 변환
    long seconds = strtol(argv[1], &end, 10);

    // 입력값 유효성 검사
    if (end == argv[1] || *end != '\0' ||
        errno == ERANGE || seconds < 0 ||
        seconds > UINT_MAX)
    {
        fprintf(stderr, "유효하지 않은 입력입니다. '%s'\n", argv[1]);
        return 1;
    }


    sleep(seconds);
    return 0;
}

int cmd_whoami(int argc, char *argv[])
{
    if (argc != 1)
    {
        fprintf(stderr, "Usage: whoami\n");
        return 1;
    }

    uid_t uid = geteuid();
    struct passwd *user = getpwuid(uid);

    if (user == NULL)
    {
        fprintf(stderr, "사용자 이름을 가져올 수 없습니다.\n");
        return 1;
    }

    printf("%s\n", user->pw_name);
    return 0;
}

int cmd_hostname(int argc, char *argv[])
{
    if (argc != 1)
    {
        fprintf(stderr, "Usage: hostname\n");
        return 1;
    }

    char hostname[256];
    if (gethostname(hostname, sizeof(hostname)) < 0)
    {
        perror("hostname");
        return 1;
    }

    hostname[sizeof(hostname) - 1] = '\0';
    printf("%s\n", hostname);
    return 0;
}