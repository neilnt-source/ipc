wanna see all signal
kill -l
register a signal with a function
#include "stdio.h"
#include "signal.h"
#include "unistd.h"
volatile sig_atomic_t got_sigint = 0;

void handler(int sig)
{
    got_sigint = 1;
}

int main()
{
    signal(SIGINT, handler);

    while (1)
    {
        if (got_sigint)
        {
            printf("bingo\n");
            got_sigint = 0;
        }
        sleep(1);
    }
}

send signal from a process to another process
send signal SIGINT from child to parent
#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <sys/types.h>

void handler(int sig)
{
    if (sig == SIGINT)
    {
        printf("Parent received SIGINT from child\n");
    }
}

int main()
{
    pid_t pid;

    signal(SIGINT, handler);

    pid = fork();

    if (pid == 0)
    {
        // Child
        sleep(1);  // ensure parent is ready
        kill(getppid(), SIGINT);
    }
    else
    {
        // Parent
        while (1)
            pause();   // wait for signals
    }
}

