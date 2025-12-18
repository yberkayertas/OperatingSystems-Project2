#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define BUFFER_SIZE 25

int buffer[BUFFER_SIZE];
int count = 0;

sem_t empty, full;
pthread_mutex_t lock;

/* Generates even numbers between 1 and 5000 */
int produce_even() {
    return (rand() % 2500 + 1) * 2;
}

void* producer(void* arg) {
    while (1) {
        int item = produce_even();

        sem_wait(&empty);                 // Wait for empty slot
        pthread_mutex_lock(&lock);        // Enter critical section

        buffer[count] = item;
        count++;
        printf("[PRODUCER] Produced %d | Count: %d\n", item, count);

        pthread_mutex_unlock(&lock);      // Exit critical section
        sem_post(&full);                  // Signal full slot

        sleep(rand() % 2);
    }
    return NULL;
}

void* consumer(void* arg) {
    while (1) {
        sem_wait(&full);                  // Wait for full slot
        pthread_mutex_lock(&lock);        // Enter critical section

        int item = buffer[count - 1];
        count--;
        printf("[CONSUMER] Consumed %d | Count: %d\n", item, count);

        pthread_mutex_unlock(&lock);      // Exit critical section
        sem_post(&empty);                 // Signal empty slot

        sleep(rand() % 2);
    }
    return NULL;
}

int main() {
    pthread_t producer_thread, consumer_thread;

    sem_init(&empty, 0, BUFFER_SIZE);
    sem_init(&full, 0, 0);
    pthread_mutex_init(&lock, NULL);

    pthread_create(&producer_thread, NULL, producer, NULL);
    pthread_create(&consumer_thread, NULL, consumer, NULL);

    pthread_join(producer_thread, NULL);
    pthread_join(consumer_thread, NULL);

    return 0;
}
