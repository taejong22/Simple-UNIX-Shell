#ifndef MY_SIGNAL_H
#define MY_SIGNAL_H

#include <signal.h>

typedef void (*SigHandler)(int);

void set_sigaction(int signo, SigHandler func);
void signal_action(int signo);

#endif // MY_SIGNAL_H