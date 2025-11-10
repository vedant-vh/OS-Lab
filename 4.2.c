#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define NUM_STUDENTS 5
#define NUM_CHAIRS 3

sem_t ta_sleep;          // TA sleeps when no students
sem_t student_ready;     // Students signal when they need help
pthread_mutex_t chair_mutex; // Protects access to 'waiting' variable

int waiting = 0;         // Number of waiting students
int chairs[NUM_CHAIRS];  // Queue for waiting students
int front = 0, rear = 0; // Circular queue pointers

// Function for TA (Teaching Assistant)
void* ta_function(void* arg) {
    while (1) {
        sem_wait(&student_ready);         // Wait until a student arrives
        pthread_mutex_lock(&chair_mutex);

        if (waiting > 0) {
            waiting--;
            int student_id = chairs[front];
            front = (front + 1) % NUM_CHAIRS;

            printf("👨‍🏫 TA is helping Student %d. Waiting students: %d\n", student_id, waiting);
            pthread_mutex_unlock(&chair_mutex);

            sem_post(&ta_sleep);          // TA is awake, helping student
            sleep(2);                     // Simulate helping time
            printf("✅ Student %d is done getting help.\n", student_id);
        } 
        else {
            pthread_mutex_unlock(&chair_mutex);
        }
    }
}

// Function for Students
void* student_function(void* arg) {
    int id = *(int*)arg;
    while (1) {
        printf("👨‍🎓 Student %d is programming.\n", id);
        sleep(rand() % 5 + 1);            // Simulate programming before needing help

        pthread_mutex_lock(&chair_mutex);

        if (waiting < NUM_CHAIRS) {
            chairs[rear] = id;
            rear = (rear + 1) % NUM_CHAIRS;
            waiting++;
            printf("👨‍🎓 Student %d is waiting. Total waiting: %d\n", id, waiting);

            pthread_mutex_unlock(&chair_mutex);

            sem_post(&student_ready);     // Notify TA that student is waiting
            sem_wait(&ta_sleep);          // Wait until TA helps

            printf("💡 Student %d got help and is leaving TA’s office.\n", id);
        }
        else {
            pthread_mutex_unlock(&chair_mutex);
            printf("🚪 Student %d found no empty chair. Leaving and will come later.\n", id);
        }
    }
}

int main() {
    pthread_t ta_thread;
    pthread_t student_threads[NUM_STUDENTS];
    int student_ids[NUM_STUDENTS];

    // Initialize semaphores and mutex
    sem_init(&ta_sleep, 0, 0);
    sem_init(&student_ready, 0, 0);
    pthread_mutex_init(&chair_mutex, NULL);

    printf("\n==============================\n");
    printf("💤 SLEEPING TEACHING ASSISTANT PROBLEM 🧑‍🏫\n");
    printf("==============================\n\n");

    // Create TA thread
    pthread_create(&ta_thread, NULL, ta_function, NULL);

    // Create student threads
    for (int i = 0; i < NUM_STUDENTS; i++) {
        student_ids[i] = i + 1;
        pthread_create(&student_threads[i], NULL, student_function, &student_ids[i]);
        sleep(1); // small delay to simulate staggered student arrival
    }

    // Join threads (infinite loop simulation)
    pthread_join(ta_thread, NULL);
    for (int i = 0; i < NUM_STUDENTS; i++) {
        pthread_join(student_threads[i], NULL);
    }

    // Cleanup (not reached in infinite simulation)
    pthread_mutex_destroy(&chair_mutex);
    sem_destroy(&ta_sleep);
    sem_destroy(&student_ready);

    return 0;
}

