#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MAX 100

// Define message structure
struct msg_buffer {
    long msg_type;
    char msg_text[MAX];
};

int main() {
    key_t key;
    int msgid;
    struct msg_buffer message;
    int type = 1; // Start message type from 1

    // Generate unique key
    key = ftok("progfile", 65);

    // Create message queue
    msgid = msgget(key, 0666 | IPC_CREAT);
    if (msgid == -1) {
        perror("msgget");
        exit(1);
    }

    printf("📤 Sender Process Started (PID: %d)\n", getpid());
    printf("Enter messages (type 'exit' to quit):\n");

    while (1) {
        printf("\nEnter message: ");
        fgets(message.msg_text, MAX, stdin);
        message.msg_text[strcspn(message.msg_text, "\n")] = '\0'; // Remove newline

        if (strcmp(message.msg_text, "exit") == 0) {
            message.msg_type = type;
            msgsnd(msgid, &message, sizeof(message.msg_text), 0);
            break;
        }

        message.msg_type = type++;
        if (msgsnd(msgid, &message, sizeof(message.msg_text), 0) == -1) {
            perror("msgsnd");
        } else {
            printf("✅ Sent (type=%ld): %s\n", message.msg_type, message.msg_text);
        }
    }

    printf("\nSender exiting...\n");
    return 0;
}

