// 2.1 Demonstration of fork(), wait(), Zombie and Orphan processes
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

// Bubble Sort - used by Parent
void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Insertion Sort - used by Child
void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

int main() {
    int n;
    printf("Enter number of integers: ");
    scanf("%d", &n);

    int arr[n];
    printf("Enter %d integers:\n", n);
    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    }

    // ==================== CHILD PROCESS ====================
    else if (pid == 0) {
        printf("\n--- CHILD PROCESS ---\n");
        printf("Child PID: %d, Parent PID: %d\n", getpid(), getppid());

        insertionSort(arr, n);
        printf("Child (Insertion Sort) Output: ");
        for (int i = 0; i < n; i++)
            printf("%d ", arr[i]);
        printf("\n");

        printf("Child sleeping for 5 seconds...\n");
        sleep(5);

        printf("After sleep, child's parent PID: %d\n", getppid());
        printf("Child exiting...\n");
    }

    // ==================== PARENT PROCESS ====================
    else {
        printf("\n--- PARENT PROCESS ---\n");
        printf("Parent PID: %d, Child PID: %d\n", getpid(), pid);

        bubbleSort(arr, n);
        printf("Parent (Bubble Sort) Output: ");
        for (int i = 0; i < n; i++)
            printf("%d ", arr[i]);
        printf("\n");

        // ------------------ ZOMBIE DEMO ------------------
        printf("\n--- ZOMBIE PROCESS DEMO ---\n");
        printf("Parent sleeping for 10 seconds while child exits...\n");
        sleep(10);
        printf("Run 'ps -l' in another terminal during this time to see child as <defunct> (Zombie)\n");

        // Uncomment below line to remove zombie (normal cleanup)
        // wait(NULL);

        // ------------------ ORPHAN DEMO ------------------
        printf("\n--- ORPHAN PROCESS DEMO ---\n");
        printf("Parent exiting before child — child becomes orphan.\n");
        printf("Check with 'ps -l' (child’s new parent PID will be 1)\n\n");
        exit(0);
    }

    return 0;
}

