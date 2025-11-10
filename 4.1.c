#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define BUFFER_SIZE 5  // Pizza counter can hold 5 pizzas
int buffer[BUFFER_SIZE];  // Shared buffer (pizza slots)
int in = 0, out = 0;      // Buffer indices

sem_t empty;   // Semaphore for empty slots
sem_t full;    // Semaphore for filled slots
pthread_mutex_t mutex; // Mutex for mutual exclusion

// 👨‍🍳 Producer Function (Mr. Simpson)
void* producer(void* arg) {
    int pizza = 1;
    while (1) {
        sem_wait(&empty);                // Wait if no empty slot
        pthread_mutex_lock(&mutex);      // Lock shared buffer

        buffer[in] = pizza;              // Put pizza on counter
        printf("👨‍🍳 Mr. Simpson baked Pizza %d and placed it on counter (slot %d)\n", pizza, in + 1);
        in = (in + 1) % BUFFER_SIZE;     // Move circularly
        pizza++;

        pthread_mutex_unlock(&mutex);    // Unlock buffer
        sem_post(&full);                 // Increase filled slot count
        sleep(1);                        // Simulate baking time
    }
}

// 🍕 Consumer Function (Joey Tribbiani)
void* consumer(void* arg) {
    while (1) {
        sem_wait(&full);                 // Wait if counter empty
        pthread_mutex_lock(&mutex);      // Lock shared buffer

        int pizza = buffer[out];         // Pick up pizza
        printf("🍕 Joey Tribbiani ate Pizza %d from counter (slot %d)\n", pizza, out + 1);
        out = (out + 1) % BUFFER_SIZE;   // Move circularly

        pthread_mutex_unlock(&mutex);    // Unlock buffer
        sem_post(&empty);                // Increase empty slot count
        sleep(2);                        // Simulate eating time
    }
}

int main() {
    pthread_t prod_thread, cons_thread;

    // Initialize mutex and semaphores
    pthread_mutex_init(&mutex, NULL);
    sem_init(&empty, 0, BUFFER_SIZE);
    sem_init(&full, 0, 0);

    printf("\n==============================\n");
    printf("🍕 PRODUCER - CONSUMER PROBLEM 🍕\n");
    printf("==============================\n");
    printf("Producer: Mr. Simpson\nConsumer: Joey Tribbiani\n\n");

    // Create producer and consumer threads
    pthread_create(&prod_thread, NULL, producer, NULL);
    pthread_create(&cons_thread, NULL, consumer, NULL);

    // Wait for both threads (infinite loop demo)
    pthread_join(prod_thread, NULL);
    pthread_join(cons_thread, NULL);

    // Cleanup (not reached in infinite version)
    pthread_mutex_destroy(&mutex);
    sem_destroy(&empty);
    sem_destroy(&full);

    return 0;
}

