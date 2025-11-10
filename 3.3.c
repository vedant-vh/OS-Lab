#include<limits.h>
#include<stdio.h>
#include<stdlib.h>

struct process {
	char name[20];
	int arrival, burst, completion, waiting, turnaround;
	int remaining, done;
};

void roundrobin(struct process p[], int n, int quantum){
	for (int i=0; i<n; i++){
		p[i].remaining = p[i].burst;
		p[i].done = 0;
	}
	
	int time=0, completed = 0;
	float total_waiting = 0, total_tat=0;
	int queue[50], front=0, rear=0, visited[10] = {0};
	
	//int first = 0;
        //for (int i = 1; i < n; i++) {
          //  if (p[i].arrival < p[first].arrival)
            //    first = i;
        //}
        //int time = p[first].arrival;
        //queue[rear++] = first;
        //visited[first] = 1;

	
	printf("Gantt chart: \n");
	//print time
	queue[rear++] = 0;
	visited[0] = 1;
	while (completed != n){
		if (front == rear){
			time++;
			for (int i=0; i<n; i++){
				if (p[i].arrival <= time && p[i].remaining > 0 && !visited[i]){
					queue[rear++] = i;
					visited[i] = 1;
				}
			}
			continue;
		}
		
		int idx = queue[front++];
		
		if (time < p[idx].arrival) time = p[idx].arrival;
		
		printf("| %s", p[idx].name);
		
		if (p[idx].remaining <= quantum){
			time += p[idx].remaining;
			p[idx].remaining = 0;
			p[idx].completion = time;
			p[idx].turnaround = p[idx].completion - p[idx].arrival;
                        p[idx].waiting = p[idx].turnaround - p[idx].burst;
                        total_waiting += p[idx].waiting;
                        total_tat += p[idx].turnaround;
                        p[idx].done = 1;
                        completed++;
		}
		else{
			time += quantum;
			p[idx].remaining -= quantum;
		}
		
		//print time
		
		for (int i=0; i<n; i++){
			if (p[i].arrival <= time && p[i].remaining > 0 && !visited[i]){
				queue[rear++] = i;
				visited[i] = 1;
			}
		}
		
		if (p[idx].remaining > 0){
			queue[rear++] = idx;
		}
		
	}	
		
		printf("|\n");
    	printf("\nAverage Waiting Time: %.2f", total_waiting / n);
    	printf("\nAverage Turnaround Time: %.2f\n", total_tat / n);
    	printf("---------------------------------------------\n");
		
		
		
	
}


int main() {
    int n, choice, quantum;
    struct process p[10];

    printf("Enter number of processes: ");
    scanf("%d", &n);

    printf("Process   Arrival Time   Burst Time\n");
    for (int i = 0; i < n; i++) {
        printf("p%d\t", i + 1);
        scanf("%d%d", &p[i].arrival, &p[i].burst);
        snprintf(p[i].name, sizeof(p[i].name), "p%d", i + 1);
    }

    while (1) {
        printf("\n=============================================\n");
        printf("3. Round Robin Scheduling\n");
        printf("4. Exit\n");
        printf("=============================================\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 3:
                printf("Enter Time Quantum: ");
                scanf("%d", &quantum);
                roundrobin(p, n, quantum);
                break;
            case 4:
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid choice! Try again.\n");
        }
    }
}

















