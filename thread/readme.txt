join = wait thread to finish 
detach = do not wait auto clear
#include "stdio.h"
#include "pthread.h"
#include "unistd.h"
void *function()
{
    printf("thread running\n");
    sleep(2);
}
int main()
{
    pthread_t thread_id;
    pthread_create(&thread_id,NULL,function,NULL);
    sleep(5);
    printf("thread finish");
    return 0;
}

example use join
#include "stdio.h"
#include "pthread.h"
#include "unistd.h"
void *function()
{
    printf("thread running\n");
    sleep(2);
}
int main()
{
    pthread_t thread_id;
    pthread_create(&thread_id,NULL,function,NULL);
    pthread_join(thread_id, NULL);
    printf("thread finish");
    return 0;
}

example using detach
#include "stdio.h"
#include "pthread.h"
#include "unistd.h"
void *function()
{
    printf("thread running\n");
    sleep(2);
}
int main()
{
    pthread_t thread_id;
    pthread_create(&thread_id,NULL,function,NULL);
    pthread_join(thread_id, NULL);
    printf("thread finish");
    return 0;
}


thread unsynchronization and use mutex for synchronization
#include <stdio.h>
#include <pthread.h>
#include <stdint.h>
    pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
void* function1(void* arg)
{
    uint32_t* val = (uint32_t*)arg;
    pthread_mutex_lock(&lock);
    for (int i = 0; i < 100000; i++)
    {
        (*val)++;   // NOT synchronized
    }
    pthread_mutex_unlock(&lock);
    return NULL;
}

void* function2(void* arg)
{
    uint32_t* val = (uint32_t*)arg;
    pthread_mutex_lock(&lock);
    for (int i = 0; i < 200000; i++)
    {
        (*val)++;   // NOT synchronized
    }
    pthread_mutex_unlock(&lock);
    return NULL;
}

int main()
{

    pthread_mutex_init(&lock, NULL);
    uint32_t val = 0;
    pthread_t thread_id_1, thread_id_2;

    pthread_create(&thread_id_1, NULL, function1, &val);
    pthread_create(&thread_id_2, NULL, function2, &val);

    // WAIT for threads to finish
    pthread_join(thread_id_1, NULL);
    pthread_join(thread_id_2, NULL);

    printf("val = %u\n", val);
    return 0;
}
