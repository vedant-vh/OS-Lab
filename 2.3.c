// 2.3 Program: Generate prime numbers in child process using fork()
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

// Function to check if a number is prime
int isPrime(int num) {
    if (num < 2) return 0;
    for (int i = 2; i * i <= num; i++)
        if (num % i == 0)
            return 0;
    return 1;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <positive_integer>\n", argv[0]);
        exit(1);
    }

    int n = atoi(argv[1]);
    if (n <= 0) {
        fprintf(stderr, "Error: Please enter a positive integer.\n");
        exit(1);
    }

    pid_t pid = fork();

    if (pid < 0) {
        perror("fork failed");
        exit(1);
    }

    // ------------------ CHILD PROCESS ------------------
    else if (pid == 0) {
        printf("\n--- CHILD PROCESS ---\n");
        printf("Child PID: %d, Parent PID: %d\n", getpid(), getppid());
        printf("Generating first %d prime numbers:\n", n);

        int count = 0, num = 2;
        while (count < n) {
            if (isPrime(num)) {
                printf("%d ", num);
                count++;
            }
            num++;
        }
        printf("\nChild completed generating primes.\n");
        exit(0);
    }

    // ------------------ PARENT PROCESS ------------------
    else {
        printf("\n--- PARENT PROCESS ---\n");
        printf("Parent PID: %d, Child PID: %d\n", getpid(), pid);
        printf("Parent waiting for child to complete...\n");

        wait(NULL);
        printf("Child finished. Parent exiting.\n");
    }

    return 0;
}

