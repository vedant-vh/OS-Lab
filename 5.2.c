#include <stdio.h>
#include <stdlib.h>

int n, m;
int alloc[10][10], max[10][10], need[10][10], avail[10];
int finish[10], safeseq[10];

// Function to read data from state.txt
void readData() {
    FILE *fp = fopen("state.txt", "r");
    if (fp == NULL) {
        printf("Error: Cannot open state.txt\n");
        exit(1);
    }

    fscanf(fp, "Number of Processes %d", &n);
    fscanf(fp, "Number of Resources %d", &m);

    // Allocation Matrix
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            fscanf(fp, "%d", &alloc[i][j]);

    // Max Matrix
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            fscanf(fp, "%d", &max[i][j]);

    // Available Vector
    for (int i = 0; i < m; i++)
        fscanf(fp, "%d", &avail[i]);

    fclose(fp);
}

// Function to calculate Need Matrix
void calculateNeed() {
    for (int i = 0; i < n; i++) {
        finish[i] = 0;
        for (int j = 0; j < m; j++)
            need[i][j] = max[i][j] - alloc[i][j];
    }
}

// Function to display Need Matrix
void displayNeed() {
    printf("\nNeed Matrix:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++)
            printf("%d ", need[i][j]);
        printf("\n");
    }
}

// Function to check if system is in SAFE state
int isSafe() {
    int work[m], count = 0;

    for (int i = 0; i < m; i++)
        work[i] = avail[i];
    for (int i = 0; i < n; i++)
        finish[i] = 0;

    while (count < n) {
        int found = 0;
        for (int i = 0; i < n; i++) {
            if (finish[i] == 0) {
                int j;
                for (j = 0; j < m; j++)
                    if (need[i][j] > work[j])
                        break;
                if (j == m) {
                    for (int k = 0; k < m; k++)
                        work[k] += alloc[i][k];
                    safeseq[count++] = i;
                    finish[i] = 1;
                    found = 1;
                }
            }
        }
        if (!found) {
            printf("\nSystem is in an UNSAFE STATE ❌\n");
            return 0;
        }
    }

    printf("\nSystem is in a SAFE STATE ✅\nSafe Sequence: ");
    for (int i = 0; i < n; i++)
        printf("P%d ", safeseq[i]);
    printf("\n");
    return 1;
}

// Function to process a new resource request
void resourceRequest() {
    int p, req[10];

    printf("\nEnter process number making the request (0 - %d): ", n - 1);
    scanf("%d", &p);

    printf("Enter resource request vector (%d values): ", m);
    for (int i = 0; i < m; i++)
        scanf("%d", &req[i]);

    // Step 1: Check request ≤ need
    for (int i = 0; i < m; i++) {
        if (req[i] > need[p][i]) {
            printf("Error: Process exceeded its maximum claim!\n");
            return;
        }
    }

    // Step 2: Check request ≤ available
    for (int i = 0; i < m; i++) {
        if (req[i] > avail[i]) {
            printf("Resources not available — process must wait.\n");
            return;
        }
    }

    // Step 3: Pretend allocation
    for (int i = 0; i < m; i++) {
        avail[i] -= req[i];
        alloc[p][i] += req[i];
        need[p][i] -= req[i];
    }

    // Step 4: Check if new state is safe
    if (isSafe())
        printf("Request CAN be granted — system remains SAFE ✅\n");
    else {
        printf("Request CANNOT be granted — system would be UNSAFE ❌\n");
        // Rollback
        for (int i = 0; i < m; i++) {
            avail[i] += req[i];
            alloc[p][i] -= req[i];
            need[p][i] += req[i];
        }
    }
}

int main() {
    readData();
    calculateNeed();
    displayNeed();

    // Check system safety
    isSafe();

    // Handle new request
    resourceRequest();

    return 0;
}

