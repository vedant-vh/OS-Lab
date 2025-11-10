#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <unistd.h>

#define SHM_SIZE 1024  // 1 KB shared memory

struct shared_data {
    int flag;          // 0 = empty, 1 = data ready
    char message[SHM_SIZE];
};

int main() {
    key_t key;
    int shmid;
    struct shared_data *shm;

    // Generate unique key
    key = ftok("shmfile", 65);

    // Create shared memory segment
    shmid = shmget(key, sizeof(struct shared_data), 0666 | IPC_CREAT);
    if (shmid == -1) {
        perror("shmget");
        exit(1);
    }

    // Attach shared memory
    shm = (struct shared_data*) shmat(shmid, NULL, 0);
    if (shm == (void*) -1) {
        perror("shmat");
        exit(1);
    }

    printf("🖥️ Server Process Started (PID: %d)\n", getpid());
    printf("Enter message to send (type 'exit' to stop):\n");

    while (1) {
        printf("\nEnter message: ");
        fgets(shm->message, SHM_SIZE, stdin);
        shm->message[strcspn(shm->message, "\n")] = '\0'; // Remove newline

        shm->flag = 1; // Data is ready for client
        printf("✅ Message written to shared memory: \"%s\"\n", shm->message);

        if (strcmp(shm->message, "exit") == 0)
            break;

        // Wait for client to read
        printf("⏳ Waiting for client to read...\n");
        while (shm->flag == 1)
            sleep(1);  // Simple wait
    }

    // Detach and delete shared memory
    shmdt(shm);
    shmctl(shmid, IPC_RMID, NULL);

    printf("🧹 Shared memory cleaned up. Server exiting.\n");
    return 0;
}

