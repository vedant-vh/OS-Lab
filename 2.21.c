// parent.c — Parent sorts array and passes to child using execve()
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

// Bubble sort function
void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
}

int main() {
    int n;
    printf("Enter number of elements: ");
    scanf("%d", &n);

    int arr[n];
    printf("Enter %d integers:\n", n);
    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    // Sort the array
    bubbleSort(arr, n);
    printf("\nParent (Sorted Array): ");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");

    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    }

    else if (pid == 0) {
        // -------------- CHILD PROCESS --------------
        printf("\nChild process created. Executing binary search program...\n");

        // Convert array elements to strings
        char *args[n + 3];
        args[0] = "./child"; // name of program to execute

        for (int i = 0; i < n; i++) {
            char *num = malloc(10);
            sprintf(num, "%d", arr[i]);
            args[i + 1] = num;
        }

        args[n + 1] = NULL; // end of argument list

        // Execute child program using execve
        execve("./child", args, NULL);

        perror("execve failed");
        exit(1);
    }

    else {
        // -------------- PARENT PROCESS --------------
        wait(NULL); // wait for child to finish
        printf("\nParent process completed.\n");
    }

    return 0;
}

