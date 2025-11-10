#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <string.h>

#define MAX 100

// Define message structure
struct msg_buffer {
    long msg_type;
    char msg_text[MAX];
};

// Convert string to uppercase
void to_uppercase(char *str) {
    for (int i = 0; str[i]; i++)
        str[i] = toupper(str[i]);
}

int main() {
    key_t key;
    int msgid;
    struct msg_buffer message;

    // Generate same key as sender
    key = ftok("progfile", 65);

    // Access message queue
    msgid = msgget(key, 0666 | IPC_CREAT);
    if (msgid == -1) {
        perror("msgget");
        exit(1);
    }

    printf("📥 Receiver Process Started (PID: %d)\n", getpid());

    while (1) {
        // Receive message from queue
        if (msgrcv(msgid, &message, sizeof(message.msg_text), 0, 0) == -1) {
            perror("msgrcv");
            exit(1);
        }

        if (strcmp(message.msg_text, "exit") == 0) {
            printf("\n❌ 'exit' received. Cleaning up message queue...\n");
            msgctl(msgid, IPC_RMID, NULL);
            printf("✅ Message queue deleted successfully.\n");
            break;
        }

        to_uppercase(message.msg_text);
        printf("🟢 Received (type=%ld): %s\n", message.msg_type, message.msg_text);
    }

    return 0;
}

