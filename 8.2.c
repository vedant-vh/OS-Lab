#include <stdio.h>
#include <stdlib.h>

#define CYLINDERS 500   // Disk cylinders 0–499

// Function to sort requests in ascending order
void sort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
}

// ------------------ SCAN ALGORITHM ------------------
int SCAN(int req[], int n, int head) {
    int total = 0;
    int pos = 0;

    sort(req, n);

    // Find first request greater than head
    for (int i = 0; i < n; i++)
        if (req[i] > head) {
            pos = i;
            break;
        }

    printf("\n--- SCAN ---\nHead movement sequence:\n%d", head);

    // Move towards higher cylinders first
    for (int i = pos; i < n; i++) {
        total += abs(req[i] - head);
        head = req[i];
        printf(" -> %d", head);
    }

    // Reach end of disk (499)
    total += (CYLINDERS - 1 - head);
    head = CYLINDERS - 1;
    printf(" -> %d", head);

    // Now move backwards
    for (int i = pos - 1; i >= 0; i--) {
        total += abs(req[i] - head);
        head = req[i];
        printf(" -> %d", head);
    }

    printf("\nTotal Head Movement (SCAN) = %d", total);
    printf("\nAverage Seek Distance = %.2f\n", (float)total / n);

    return total;
}

// ------------------ LOOK ALGORITHM ------------------
int LOOK(int req[], int n, int head) {
    int total = 0;
    int pos = 0;

    sort(req, n);

    // Find first request greater than head
    for (int i = 0; i < n; i++)
        if (req[i] > head) {
            pos = i;
            break;
        }

    printf("\n--- LOOK ---\nHead movement sequence:\n%d", head);

    // Move towards higher requests first
    for (int i = pos; i < n; i++) {
        total += abs(req[i] - head);
        head = req[i];
        printf(" -> %d", head);
    }

    // Reverse direction (go to last lower request)
    for (int i = pos - 1; i >= 0; i--) {
        total += abs(req[i] - head);
        head = req[i];
        printf(" -> %d", head);
    }

    printf("\nTotal Head Movement (LOOK) = %d", total);
    printf("\nAverage Seek Distance = %.2f\n", (float)total / n);

    return total;
}

// ------------------ MAIN FUNCTION ------------------
int main() {
    int req[] = {20, 229, 39, 450, 18, 145, 120, 380, 20, 250};
    int n = sizeof(req) / sizeof(req[0]);
    int head = 185;

    printf("Disk Scheduling Algorithms: SCAN vs LOOK\n");
    printf("--------------------------------------------------\n");
    printf("Disk Cylinders: 0 – %d\n", CYLINDERS - 1);
    printf("Initial Head Position: %d\n", head);
    printf("Pending Requests: ");
    for (int i = 0; i < n; i++) printf("%d ", req[i]);
    printf("\n--------------------------------------------------\n");

    // Run both algorithms
    int scanTotal = SCAN(req, n, head);
    printf("--------------------------------------------------\n");
    int lookTotal = LOOK(req, n, head);
    printf("--------------------------------------------------\n");

    // Compare results
    if (scanTotal < lookTotal)
        printf("\n✅ SCAN performed better (less head movement).\n");
    else if (lookTotal < scanTotal)
        printf("\n✅ LOOK performed better (less head movement).\n");
    else
        printf("\nBoth algorithms performed equally.\n");

    printf("--------------------------------------------------\n");
    printf("Conclusion: LOOK avoids unnecessary full-end travel, usually resulting in less head movement.\n");

    return 0;
}

