#ifndef DISPATCHER_H
#define DISPATCHER_H

#include "builtin_command.h"
#include "external_command.h"

#include <stdbool.h>
#include <stddef.h>

typedef enum
{
    UNKNOWN,
    LS,
    PWD,
    CD,
    MKDIR,
    RMDIR,
    LN,
    CP,
    RM,
    MV,
    CAT,
    GREP,
    EXIT,
    CLEAR,
    ECHO,
    SLEEP,
    WHOAMI,
    HOSTNAME
} CommandType;

typedef int (*CommandHandler)(int argc, char *argv[]);

typedef struct
{
    CommandType type;
    const char *command_name; // 명령어 이름
    CommandHandler handler;   // 실행할 함수 포인터
    bool requires_parent;     // 부모 프로세스에서 실행할지 여부

} CommandEntry;

const CommandEntry *findCommand(const char *command_name);

#endif // DISPATCHER_H