#include<stdio.h>
#include<stdlib.h>
#include<limits.h>

struct process {
	char name[20];
	int arrival,burst, completion, waiting, turnaround;
	int done, remaining;
};

void fcfs(struct process p[], int n){

	printf("FCFS\n");	
	
	for (int i=0; i<n-1; i++){
		for (int j=i+1; j<n; j++){
			if (p[i].arrival > p[j].arrival){
				struct process temp = p[i];
				p[i] = p[j];
				p[j] = temp;
			}
		}
	}
	
	int time = 0;
	float total_waiting = 0, total_tat = 0;
	printf("Gantt chart\n");
	for (int i=0; i<n; i++){
		if (time < p[i].arrival){
			time = p[i].arrival;
		}
		p[i].completion = time + p[i].burst;
		p[i].turnaround = p[i].completion - p[i].arrival;
		p[i].waiting = p[i].turnaround - p[i].burst;
		time = p[i].completion;
		
		total_waiting += p[i].waiting;
		total_tat += p[i].turnaround;
		
		printf("| %s", p[i].name);
	}
	
	printf("|\n");
	time = 0;
	for (int i=0; i<n; i++){
		if (time < p[i].arrival) time = p[i].arrival;
		time += p[i].burst;
		printf(" %d", time);
	}
	
	printf("Total waiting = %.2f", total_waiting/n);
	printf("Total turnaround = %.2f", total_tat/n);
}

void sjf(struct process p[], int n){
	
	int completed=0,time=0, prev = -1;
	float total_tat=0, total_waiting=0;
	
	for (int i=0; i<n; i++){
		p[i].remaining = p[i].burst;
		p[i].done = 0;
	}
	
	//print gantt chart
	//print |
	//print 0
	while (completed != n){
		int idx = -1;
		int min_remaining=INT_MAX;
		for (int i=0; i<n; i++){
			if (p[i].arrival <= time && p[i].remaining>0 && p[i].remaining < min_remaining){
				min_remaining = p[i].remaining;
				idx = i;
			}
		}
		
		if(idx != -1){
			if (prev != idx){
				printf("| %s", p[idx].name);
				//print time
				prev = idx;
			}
			p[idx].remaining--;
			time++;
			
			if (p[idx].remaining == 0){
				p[idx].completion = time;
				p[idx].turnaround = p[idx].completion - p[idx].arrival;
				p[idx].waiting = p[idx].turnaround - p[idx].burst;
				p[idx].done = 1;
				total_tat += p[idx].turnaround;
				total_waiting += p[idx].waiting;
				completed++;
			}
			
		}
		else{
			time++;
		}
	}
	
	//print time
	printf("Average waiting time: %.2f", total_waiting/n);
	printf("Average turnaround time: %.2f", total_tat/n);
	
	
}

int main(){
	int n, choice;
	struct process p[10];
	printf("Enter number of processes: ");
	scanf("%d", &n);
	printf("Process		Arrival time	burst time\n");
	for (int i=0; i<n; i++){
		printf("p%d", i+1);
		scanf("%d%d", &p[i].arrival, &p[i].burst);
		snprintf(p[i].name, sizeof(p[i].name), "p%d", i+1);
	}
	
	while (1){
		printf("\n=============================================\n");
        printf("1. FCFS Scheduling\n");
        printf("2. SJF (Preemptive) Scheduling\n");
        printf("3. Exit\n");
        printf("=============================================\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                fcfs(p, n);
                break;
            case 2:
                sjf(p, n);
                break;
            case 3:
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid choice! Try again.\n");
        }
    }	
	
}
























