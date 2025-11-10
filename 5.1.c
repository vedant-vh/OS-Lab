#include<stdio.h>
#include<stdlib.h>

int main(){
	int n, m;
	printf("ENter no of processes and resources: \n");
	scanf("%d", &n);
	scanf("%d", &m);
	
	int alloc[n][m], need[n][m], max[n][m], avail[m];
	int finish[n], safeseq[n];
	
	 printf("\nEnter Allocation Matrix (%d x %d):\n", n, m);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            scanf("%d", &alloc[i][j]);

    // Input Max Matrix
    printf("\nEnter Maximum Requirement Matrix (%d x %d):\n", n, m);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            scanf("%d", &max[i][j]);

    // Input Available Resources
    printf("\nEnter Available Resources (%d):\n", m);
    for (int i = 0; i < m; i++)
        scanf("%d", &avail[i]);
        
   for (int i = 0; i < n; i++) {
        finish[i] = 0;
        for (int j = 0; j < m; j++)
            need[i][j] = max[i][j] - alloc[i][j];
    }

    // Display Need Matrix
    printf("\nNeed Matrix:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++)
            printf("%d ", need[i][j]);
        printf("\n");
    }
     
     int count = 0;
     while (count < n){
     	int found = 0;
     	for (int i=0; i<n; i++){
     		if (finish[i] == 0){
     			int j;
     			for (j=0; j<m; j++){
     				if (need[i][j] > avail[j])
     					break;
     			}
     			
     			if (j == m){
     				for (int k=0; k<m; k++){
     					avail[k] += alloc[i][k];
     				}	
     					
     					safeseq[count++] = i;
     					finish[i] = 1;
     					found = 1;
     				
     			}
     		}
     	}
     	
     	if (!found){
     		printf("\nSystem is in an UNSAFE STATE ❌\n");
            printf("Processes cannot complete due to resource shortage.\n");
            return 0;
     	}
     }
     
     printf("\nSystem is in a SAFE STATE ✅\n");
    printf("Safe sequence is: ");
    for (int i = 0; i < n; i++)
        printf("P%d ", safeseq[i]);
    printf("\n");

    return 0;
     


}



























