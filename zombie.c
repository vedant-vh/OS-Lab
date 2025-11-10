// ---------------------------
// zombie.c (Improved version)
// Demonstrate ZOMBIE process
// ---------------------------
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    pid_t pid = fork();

    if (pid < 0) {
        printf("Fork failed!\n");
        exit(1);
    }
    else if (pid == 0) {
        // Child process
        printf("Child process running (PID = %d)\n", getpid());
        printf("Child exiting now...\n");
        exit(0);
    }
    else {
        // Parent process
        printf("\nParent process (PID = %d) created child (PID = %d)\n", getpid(), pid);
        printf("Parent sleeping for 30 seconds — check zombie state now!\n");
        sleep(30); // Enough time to check from another terminal
        printf("\nParent wakes up and exiting. Zombie will be cleared.\n");
    }
    return 0;
}

