#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define N 5

// one semaphore per chopstick, room limits how many can sit
sem_t chopstick[N];
sem_t room;

void *philosopher(void *arg) {
    int id = *(int *)arg;
    // left and right chopstick numbers
    int left = id;
    int right = (id + 1) % N;

    printf("Philosopher %d is thinking\n", id);
    sleep(1);

    // only 4 philosophers may try at once (avoids deadlock)
    sem_wait(&room);
    sem_wait(&chopstick[left]);
    sem_wait(&chopstick[right]);

    // both chopsticks are held, so he can eat
    printf("Philosopher %d is eating\n", id);
    sleep(1);

    printf("Philosopher %d has finished eating\n", id);

    // put the chopsticks down and leave the room
    sem_post(&chopstick[right]);
    sem_post(&chopstick[left]);
    sem_post(&room);
    return NULL;
}

int main() {
    pthread_t t[N];
    int id[N];

    // room allows N - 1 = 4 philosophers
    sem_init(&room, 0, N - 1);
    for (int i = 0; i < N; i++)
        sem_init(&chopstick[i], 0, 1);

    for (int i = 0; i < N; i++) {
        id[i] = i;
        pthread_create(&t[i], NULL, philosopher, &id[i]);
    }
    for (int i = 0; i < N; i++)
        pthread_join(t[i], NULL);

    for (int i = 0; i < N; i++)
        sem_destroy(&chopstick[i]);
    sem_destroy(&room);
    return 0;
}

