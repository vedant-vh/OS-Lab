#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

sem_t wrt;               // Semaphore for writers
pthread_mutex_t mutex;   // Mutex to protect reader count
int readcount = 0;       // Number of readers currently reading
int flight_seats = 5;    // Shared resource (e.g., available seats)

// Function for Readers (checking flight info)
void* reader(void* arg) {
    int id = *(int*)arg;

    while (1) {
        // Entry section for readers
        pthread_mutex_lock(&mutex);
        readcount++;
        if (readcount == 1)
            sem_wait(&wrt);  // first reader locks writers
        pthread_mutex_unlock(&mutex);

        // Critical section (Reading shared data)
        printf("👀 Reader %d: Checking available seats... Seats left = %d\n", id, flight_seats);
        sleep(1);

        // Exit section for readers
        pthread_mutex_lock(&mutex);
        readcount--;
        if (readcount == 0)
            sem_post(&wrt);  // last reader releases writer
        pthread_mutex_unlock(&mutex);

        sleep(rand() % 3 + 1);  // simulate reading interval
    }
}

// Function for Writers (booking seats)
void* writer(void* arg) {
    int id = *(int*)arg;

    while (1) {
        sem_wait(&wrt);  // wait for writers' access

        // Critical section (Writing shared data)
        if (flight_seats > 0) {
            printf("🧑‍💼 Writer %d: Booking a seat... ", id);
            flight_seats--;
            printf("Seats left = %d\n", flight_seats);
        } else {
            printf("🧑‍💼 Writer %d: No seats available! Cannot book.\n", id);
        }
        sleep(2);

        sem_post(&wrt);  // release write access
        sleep(rand() % 4 + 1);  // simulate next booking attempt
    }
}

int main() {
    pthread_t read_threads[5], write_threads[2];
    int reader_ids[5], writer_ids[2];

    // Initialize semaphore and mutex
    sem_init(&wrt, 0, 1);
    pthread_mutex_init(&mutex, NULL);

    printf("\n==========================================\n");
    printf("✈️  AIRLINE RESERVATION SYSTEM (Readers–Writers Problem)\n");
    printf("==========================================\n\n");

    // Create writer threads (Reservation Agents)
    for (int i = 0; i < 2; i++) {
        writer_ids[i] = i + 1;
        pthread_create(&write_threads[i], NULL, writer, &writer_ids[i]);
    }

    // Create reader threads (Passengers)
    for (int i = 0; i < 5; i++) {
        reader_ids[i] = i + 1;
        pthread_create(&read_threads[i], NULL, reader, &reader_ids[i]);
    }

    // Join threads (infinite loop simulation)
    for (int i = 0; i < 2; i++)
        pthread_join(write_threads[i], NULL);
    for (int i = 0; i < 5; i++)
        pthread_join(read_threads[i], NULL);

    // Destroy synchronization primitives (never reached)
    sem_destroy(&wrt);
    pthread_mutex_destroy(&mutex);

    return 0;
}

