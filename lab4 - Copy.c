#include <stdio.h>
#include <pthread.h>

void *hello(void *arg) {
    printf("THREAD: Hello from the new thread, ID = %lu\n",
           (unsigned long)pthread_self());
    return NULL;
}

int main() {
    pthread_t tid;

    printf("MAIN  : creating a thread\n");
    pthread_create(&tid, NULL, hello, NULL);
    pthread_join(tid, NULL);          /* wait for the thread to finish */
    printf("MAIN  : thread has finished\n");
    return 0;
}
