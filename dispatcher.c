#include "dispatcher.h"

#include <stddef.h>
#include <string.h>

static const CommandEntry commands[] = {
    {LS, "ls", cmd_ls, false},
    {PWD, "pwd", cmd_pwd, false},
    {CD, "cd", cmd_cd, true},
    {MKDIR, "mkdir", cmd_mkdir, false},
    {RMDIR, "rmdir", cmd_rmdir, false},
    {LN, "ln", cmd_ln, false},
    {CP, "cp", cmd_cp, false},
    {RM, "rm", cmd_rm, false},
    {MV, "mv", cmd_mv, false},
    {CAT, "cat", cmd_cat, false},
    {GREP, "grep", cmd_grep, false},
    {EXIT, "exit", NULL, true},
    {CLEAR, "clear", cmd_clear, false},
    {ECHO, "echo", cmd_echo, false},
    {SLEEP, "sleep", cmd_sleep, false},
    {WHOAMI, "whoami", cmd_whoami, false},
    {HOSTNAME, "hostname", cmd_hostname, false}};

const CommandEntry *findCommand(const char *command_name)
{
    size_t count = sizeof(commands) / sizeof(commands[0]);

    for (size_t i = 0; i < count; i++)
    {
        if (strcmp(commands[i].command_name, command_name) == 0)
        {
            return &commands[i];
        }
    }

    return NULL;
}