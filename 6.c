#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PAGES 20   // Length of reference string
#define PAGE_RANGE 10  // Page numbers 0–9

// Function to generate random reference string
void generateReferenceString(int ref[]) {
    srand(time(NULL));
    for (int i = 0; i < MAX_PAGES; i++)
        ref[i] = rand() % PAGE_RANGE;
}

// ---------------- FIFO ----------------
int fifo(int ref[], int frames) {
    int frame[frames];
    int front = 0, faults = 0;

    for (int i = 0; i < frames; i++)
        frame[i] = -1;

    for (int i = 0; i < MAX_PAGES; i++) {
        int page = ref[i];
        int found = 0;

        // Check if page already in frame
        for (int j = 0; j < frames; j++) {
            if (frame[j] == page) {
                found = 1;
                break;
            }
        }

        // If not found → page fault
        if (!found) {
            frame[front] = page;
            front = (front + 1) % frames;
            faults++;
        }
    }

    return faults;
}

// ---------------- LRU ----------------
int lru(int ref[], int frames) {
    int frame[frames];
    int used[frames]; // track last used time
    int time = 0, faults = 0;

    for (int i = 0; i < frames; i++) {
        frame[i] = -1;
        used[i] = 0;
    }

    for (int i = 0; i < MAX_PAGES; i++) {
        int page = ref[i];
        int found = -1;

        // Check if page already exists
        for (int j = 0; j < frames; j++) {
            if (frame[j] == page) {
                found = j;
                break;
            }
        }

        if (found != -1) {
            used[found] = ++time; // update last used time
        } 
        else {
            // Page not found → replace least recently used
            int lruIndex = 0;
            for (int j = 1; j < frames; j++) {
                if (used[j] < used[lruIndex])
                    lruIndex = j;
            }
            frame[lruIndex] = page;
            used[lruIndex] = ++time;
            faults++;
        }
    }

    return faults;
}

// ---------------- OPTIMAL ----------------
int optimal(int ref[], int frames) {
    int frame[frames];
    int faults = 0;

    for (int i = 0; i < frames; i++)
        frame[i] = -1;

    for (int i = 0; i < MAX_PAGES; i++) {
        int page = ref[i];
        int found = 0;

        // Check if page already exists in frame
        for (int j = 0; j < frames; j++) {
            if (frame[j] == page) {
                found = 1;
                break;
            }
        }

        if (!found) {
            // Check for empty frame
            int empty = -1;
            for (int j = 0; j < frames; j++) {
                if (frame[j] == -1) {
                    empty = j;
                    break;
                }
            }

            if (empty != -1) {
                frame[empty] = page;
            } 
            else {
                // Find page that will not be used for the longest time
                int farthest = i + 1, pos = -1;
                for (int j = 0; j < frames; j++) {
                    int k;
                    for (k = i + 1; k < MAX_PAGES; k++) {
                        if (frame[j] == ref[k])
                            break;
                    }
                    if (k == MAX_PAGES) { // Not used again
                        pos = j;
                        break;
                    }
                    if (k > farthest) {
                        farthest = k;
                        pos = j;
                    }
                }
                frame[pos] = page;
            }
            faults++;
        }
    }

    return faults;
}

// ---------------- MAIN ----------------
int main() {
    int ref[MAX_PAGES];
    generateReferenceString(ref);

    printf("Generated Page Reference String (length %d):\n", MAX_PAGES);
    for (int i = 0; i < MAX_PAGES; i++)
        printf("%d ", ref[i]);
    printf("\n--------------------------------------------\n");

    printf("Frames | FIFO Faults | LRU Faults | Optimal Faults\n");
    printf("--------------------------------------------\n");

    for (int frames = 1; frames <= 7; frames++) {
        int fifoFaults = fifo(ref, frames);
        int lruFaults = lru(ref, frames);
        int optFaults = optimal(ref, frames);

        printf("  %d\t|\t%d\t|\t%d\t|\t%d\n",
               frames, fifoFaults, lruFaults, optFaults);
    }

    printf("--------------------------------------------\n");
    return 0;
}

