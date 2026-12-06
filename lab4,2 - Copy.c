#include <stdio.h>
#include <pthread.h>

int sum = 0;                          /* shared by all threads */

void *runner(void *param) {
    int n = *(int *)param;            /* get the argument */
    for (int i = 1; i <= n; i++)
        sum += i;
    pthread_exit(0);
}

int main() {
    pthread_t tid;
    int n;

    printf("Enter N: ");
    scanf("%d", &n);

    pthread_create(&tid, NULL, runner, &n);
    pthread_join(tid, NULL);

    printf("Sum of 1 to %d = %d\n", n, sum);
    return 0;
}

