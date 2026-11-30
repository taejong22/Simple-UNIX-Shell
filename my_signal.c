#include "my_signal.h"

#include <stdio.h>
#include <signal.h>

void set_sigaction(int signo, SigHandler func)
{
    struct sigaction sa;
    sa.sa_handler = func;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(signo, &sa, NULL);
}

void signal_action(int signo)
{
    if (signo == SIGINT)
    {
        signal(signo, SIG_DFL);
        raise(SIGINT);
    }

    else if (signo == SIGTSTP)
    {
        signal(SIGQUIT, SIG_DFL);
        raise(SIGQUIT);
    }
}