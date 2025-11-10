#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    }

    if (pid == 0) {
        // Child process
        printf("👶 Child Process Started\n");
        printf("   Child PID  = %d\n", getpid());
        printf("   Initial Parent PID = %d\n", getppid());

        printf("\n👶 Child sleeping for 8 seconds...\n");
        sleep(8);

        printf("\n👶 After sleep:\n");
        printf("   Child PID  = %d\n", getpid());
        printf("   New Parent PID = %d (should now be systemd/init)\n", getppid());
        printf("👶 Child is now an ORPHAN process!\n");
    } 
    else {
        // Parent process
        printf("👨 Parent Process Started\n");
        printf("   Parent PID = %d\n", getpid());
        printf("   Child PID  = %d\n", pid);

        printf("\n👨 Parent sleeping for 3 seconds, then exiting...\n");
        sleep(3);
        printf("👨 Parent exiting now — child will become orphan.\n");
        exit(0);
    }

    return 0;
}

