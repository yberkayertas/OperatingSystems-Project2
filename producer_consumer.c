#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define BUFFER_SIZE 25
int produce_even() { return (rand() % 2500 + 1) * 2;}

int buffer[BUFFER_SIZE];
int count = 0; //Number of items in the buffer

sem_t full, empty;
pthread_mutex_t lock;

void* producer(void* arg) {
    while (1) {
        int item = produce_even();
        sem_wait(&empty);                 
        pthread_mutex_lock(&lock);        
        buffer[count] = item;
        count++;
        printf("[PRODUCER] Produced %d | Count: %d\n", item, count);
        pthread_mutex_unlock(&lock);     
        sem_post(&full);                 

        sleep(rand() % 2); // Sleep for a random period
    }
    return NULL;
}

void* consumer(void* arg) {
    while (1) {
        sem_wait(&full);                  
        pthread_mutex_lock(&lock);        
        int item = buffer[count - 1];
        count--;
        printf("[CONSUMER] Consumed %d | Count: %d\n", item, count);
        pthread_mutex_unlock(&lock);     
        sem_post(&empty);                 

        sleep(rand() % 2); // Sleep for a random period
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
