// child.c — Performs binary search on sorted array
#include <stdio.h>
#include <stdlib.h>

// Binary search function
int binarySearch(int arr[], int n, int key) {
    int low = 0, high = n - 1;

    while (low <= high) {
        int mid = (low + high) / 2;
        if (arr[mid] == key)
            return mid;
        else if (arr[mid] < key)
            low = mid + 1;
        else
            high = mid - 1;
    }

    return -1;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("No array passed.\n");
        return 1;
    }

    int n = argc - 1;
    int arr[n];

    // Convert command-line arguments back to integers
    for (int i = 0; i < n; i++)
        arr[i] = atoi(argv[i + 1]);

    printf("\n--- CHILD PROGRAM (Binary Search) ---\n");
    printf("Sorted array received from parent: ");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");

    int key;
    printf("Enter element to search: ");
    scanf("%d", &key);

    int result = binarySearch(arr, n, key);
    if (result != -1)
        printf("Element %d found at position %d.\n", key, result + 1);
    else
        printf("Element %d not found in the array.\n", key);

    return 0;
}

