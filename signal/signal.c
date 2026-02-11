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
