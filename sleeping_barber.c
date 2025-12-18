#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define NUM_CUSTOMERS 7
#define NUM_CHAIRS 4

sem_t customers;
sem_t barber_sem;
pthread_mutex_t mutex;

int waiting = 0;

void* barber_thread_func(void* arg) {
    while (1) {
        sem_wait(&customers);

        pthread_mutex_lock(&mutex);
        waiting--;
        printf("Barber calls next customer.\n");
        pthread_mutex_unlock(&mutex);

        sem_post(&barber_sem);

        printf("Barber is cutting hair.\n");
        usleep((rand() % 3 + 1) * 500000);

        printf("Barber finished cutting hair.\n");

        pthread_mutex_lock(&mutex);
        if (waiting == 0) {
            printf("Barber goes to sleep.\n");
        }
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

void* customer_thread_func(void* arg) {
    int id = *(int*)arg;

    usleep((rand() % 3 + 1) * 300000);
    printf("Customer %d arrives.\n", id);

    pthread_mutex_lock(&mutex);

    if (waiting < NUM_CHAIRS) {
        waiting++;
        printf("Customer %d sits in waiting room (%d/%d chairs occupied).\n",
               id, waiting, NUM_CHAIRS + 1);

        sem_post(&customers);
        pthread_mutex_unlock(&mutex);

        sem_wait(&barber_sem);
        printf("Customer %d is getting a haircut.\n", id);
    } else {
        printf("Customer %d leaves (no available chair).\n", id);
        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

int main() {
    pthread_t barber_thread;
    pthread_t customer_threads[NUM_CUSTOMERS];
    int customer_ids[NUM_CUSTOMERS];

    srand(time(NULL));

    sem_init(&customers, 0, 0);
    sem_init(&barber_sem, 0, 0);
    pthread_mutex_init(&mutex, NULL);

    pthread_create(&barber_thread, NULL, barber_thread_func, NULL);

    for (int i = 0; i < NUM_CUSTOMERS; i++) {
        customer_ids[i] = i + 1;
        pthread_create(&customer_threads[i], NULL, customer_thread_func, &customer_ids[i]);
    }

    for (int i = 0; i < NUM_CUSTOMERS; i++) {
        pthread_join(customer_threads[i], NULL);
    }

    pthread_join(barber_thread, NULL);
    return 0;
}
