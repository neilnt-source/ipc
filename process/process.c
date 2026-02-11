#include "stdio.h"
#include "unistd.h"
#include "sys/wait.h"
int main()
{
    int status;
    pid_t new_pid = fork();
    if(new_pid ==0)
    {
        sleep(5);
        printf("child is running...");
    }
    else
    {
        wait(&status);
        printf("\nfinish waiting for child");
    }
    return 0;
}