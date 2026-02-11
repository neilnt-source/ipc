take id of a process
#include "stdio.h"
#include "unistd.h"
int main()
{
    printf("Id of current process: %d",getpid());
    return 0;
}

create a child process
use fork()
if return value is 0, it is child process else is parent
#include "stdio.h"
#include "unistd.h"
int main()
{
    pid_t new_pid = fork();
    if(new_pid ==0)
    {
        printf("this is child process-id :%d, parent-id : %d\n",getpid(),getppid());
    }
    else
    {
        printf("this is parent process-id :%d, child-id : %d\n",getpid(),new_pid);
    }
    return 0;
}

parent wait for child monitoring avoid zoombie process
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

wanna check there is zoombie process or not
ps aux | grep Z
