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

// ------------------ C-SCAN ALGORITHM ------------------
int CSCAN(int req[], int n, int head) {
    int total = 0;
    int pos = 0;
    int seq[100], idx = 0;

    sort(req, n);

    // Find the first request greater than the head
    for (int i = 0; i < n; i++) {
        if (req[i] > head) {
            pos = i;
            break;
        }
    }

    printf("\n--- C-SCAN ---\nHead movement sequence:\n%d", head);

    // Move towards higher cylinders
    for (int i = pos; i < n; i++) {
        total += abs(req[i] - head);
        head = req[i];
        printf(" -> %d", head);
    }

    // Move from last position to the end (499), then jump to 0 (jump cost = 0)
    total += (CYLINDERS - 1 - head);
    head = 0;

    // Continue from the beginning for remaining requests
    for (int i = 0; i < pos; i++) {
        total += abs(req[i] - head);
        head = req[i];
        printf(" -> %d", head);
    }

    printf("\nTotal Head Movement (C-SCAN) = %d", total);
    printf("\nAverage Seek Distance = %.2f\n", (float)total / n);

    return total;
}

// ------------------ C-LOOK ALGORITHM ------------------
int CLOOK(int req[], int n, int head) {
    int total = 0;
    int pos = 0;

    sort(req, n);

    // Find the first request greater than the head
    for (int i = 0; i < n; i++) {
        if (req[i] > head) {
            pos = i;
            break;
        }
    }

    printf("\n--- C-LOOK ---\nHead movement sequence:\n%d", head);

    // Move towards higher requests
    for (int i = pos; i < n; i++) {
        total += abs(req[i] - head);
        head = req[i];
        printf(" -> %d", head);
    }

    // Jump directly to the smallest request (no full return to 0)
    if (pos > 0) {
        total += abs(head - req[0]);
        head = req[0];
    }

    // Continue servicing the remaining lower requests
    for (int i = 0; i < pos; i++) {
        total += abs(req[i] - head);
        head = req[i];
        printf(" -> %d", head);
    }

    printf("\nTotal Head Movement (C-LOOK) = %d", total);
    printf("\nAverage Seek Distance = %.2f\n", (float)total / n);

    return total;
}

// ------------------ MAIN FUNCTION ------------------
int main() {
    int req[] = {10, 229, 39, 400, 18, 145, 120, 480, 20, 250};
    int n = sizeof(req) / sizeof(req[0]);
    int head = 85;

    printf("Disk Scheduling Algorithms: C-SCAN vs C-LOOK\n");
    printf("--------------------------------------------------\n");
    printf("Disk Cylinders: 0 – %d\n", CYLINDERS - 1);
    printf("Initial Head Position: %d\n", head);
    printf("Pending Requests: ");
    for (int i = 0; i < n; i++) printf("%d ", req[i]);
    printf("\n--------------------------------------------------\n");

    // Run both algorithms
    int cscanTotal = CSCAN(req, n, head);
    printf("--------------------------------------------------\n");
    int clookTotal = CLOOK(req, n, head);
    printf("--------------------------------------------------\n");

    // Compare results
    if (cscanTotal < clookTotal)
        printf("\n✅ C-SCAN performed better (less head movement).\n");
    else if (clookTotal < cscanTotal)
        printf("\n✅ C-LOOK performed better (less head movement).\n");
    else
        printf("\nBoth algorithms performed equally.\n");

    printf("--------------------------------------------------\n");
    printf("Conclusion: C-LOOK avoids full end-to-start jump, usually resulting in less head movement.\n");

    return 0;
}

