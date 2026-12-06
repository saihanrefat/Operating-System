#include <stdio.h>
#include <pthread.h>

#define SIZE 5

int a[SIZE] = {12, 45, 7, 33, 21};    /* shared array */
int sum = 0, min, max;                /* results */

void *find_sum(void *arg) {
    for (int i = 0; i < SIZE; i++)
        sum += a[i];
    return NULL;
}

void *find_min(void *arg) {
    min = a[0];
    for (int i = 1; i < SIZE; i++)
        if (a[i] < min) min = a[i];
    return NULL;
}

void *find_max(void *arg) {
    max = a[0];
    for (int i = 1; i < SIZE; i++)
        if (a[i] > max) max = a[i];
    return NULL;
}

int main() {
    pthread_t t1, t2, t3;

    pthread_create(&t1, NULL, find_sum, NULL);
    pthread_create(&t2, NULL, find_min, NULL);
    pthread_create(&t3, NULL, find_max, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);

    printf("Sum = %d, Min = %d, Max = %d\n", sum, min, max);
    return 0;
}


