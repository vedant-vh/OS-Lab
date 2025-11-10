#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <unistd.h>

#define SHM_SIZE 1024

struct shared_data {
    int flag;
    char message[SHM_SIZE];
};

int main() {
    key_t key;
    int shmid;
    struct shared_data *shm;

    // Generate same key as server
    key = ftok("shmfile", 65);

    // Access shared memory
    shmid = shmget(key, sizeof(struct shared_data), 0666);
    if (shmid == -1) {
        perror("shmget");
        exit(1);
    }

    // Attach to shared memory
    shm = (struct shared_data*) shmat(shmid, NULL, 0);
    if (shm == (void*) -1) {
        perror("shmat");
        exit(1);
    }

    printf("👨‍💻 Client Process Started (PID: %d)\n", getpid());

    while (1) {
        // Wait for data to be available
        while (shm->flag == 0)
            sleep(1);

        if (strcmp(shm->message, "exit") == 0) {
            printf("\n❌ 'exit' received. Client exiting.\n");
            break;
        }

        printf("📩 Message from Server: %s\n", shm->message);

        shm->flag = 0; // Mark as read
    }

    // Detach shared memory
    shmdt(shm);
    return 0;
}

