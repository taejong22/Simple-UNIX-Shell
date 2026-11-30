#ifndef EXECUTOR_H
#define EXECUTOR_H

#include "parser.h"
#include <stdbool.h>

int executeCommands(Command *commands, int command_count, bool background);

#endif // EXECUTOR_H