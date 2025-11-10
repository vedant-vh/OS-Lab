#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

FILE *file;
pthread_mutex_t mutex;   // Mutex to protect file access
sem_t full;              // Semaphore to indicate data is ready to read
sem_t empty;             // Semaphore to indicate file is ready for writing

// ---------------- PRODUCER FUNCTION ----------------
void* producer(void* arg) {
    int data;

    for (int i = 0; i < 10; i++) {  // produce 10 numbers
        data = rand() % 10;         // random number between 0–9

        sem_wait(&empty);           // wait if file not empty
        pthread_mutex_lock(&mutex); // lock file access

        file = fopen("shared_file.txt", "w"); // open for writing
        if (file == NULL) {
            perror("Error opening file for writing");
            exit(1);
        }

        fprintf(file, "%d\n", data);
        fclose(file);

        printf("🧑‍🏭 Producer wrote number: %d\n", data);

        pthread_mutex_unlock(&mutex); // unlock file
        sem_post(&full);              // signal consumer that data is ready

        sleep(rand() % 2);  // simulate production time (0–1 second)
    }

    pthread_exit(NULL);
}

// ---------------- CONSUMER FUNCTION ----------------
void* consumer(void* arg) {
    int value;

    for (int i = 0; i < 10; i++) {
        sem_wait(&full);             // wait until producer writes data
        pthread_mutex_lock(&mutex);  // lock file access

        file = fopen("shared_file.txt", "r"); // open for reading
        if (file == NULL) {
            perror("Error opening file for reading");
            exit(1);
        }

        fscanf(file, "%d", &value);
        fclose(file);

        printf("👨‍💻 Consumer read number: %d\n", value);

        pthread_mutex_unlock(&mutex); // unlock file
        sem_post(&empty);             // signal producer to write again

        sleep(1); // simulate consumption time
    }

    pthread_exit(NULL);
}

// ---------------- MAIN FUNCTION ----------------
int main() {
    pthread_t prod_thread, cons_thread;

    srand(time(NULL)); // random seed

    // Initialize mutex and semaphores
    pthread_mutex_init(&mutex, NULL);
    sem_init(&full, 0, 0);   // file initially empty (no data ready)
    sem_init(&empty, 0, 1);  // ready for producer

    printf("\n==============================\n");
    printf("📁 FILE-BASED PRODUCER–CONSUMER PROBLEM\n");
    printf("==============================\n\n");

    // Create producer and consumer threads
    pthread_create(&prod_thread, NULL, producer, NULL);
    pthread_create(&cons_thread, NULL, consumer, NULL);

    // Wait for both threads to complete
    pthread_join(prod_thread, NULL);
    pthread_join(cons_thread, NULL);

    // Cleanup
    pthread_mutex_destroy(&mutex);
    sem_destroy(&full);
    sem_destroy(&empty);

    printf("\n✅ Producer–Consumer synchronization completed successfully.\n");

    return 0;
}

