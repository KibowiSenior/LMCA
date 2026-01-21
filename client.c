#include <stdio.h>
#include <unistd.h>
#include <arpa/inet.h>

#define TARGET_IP "127.0.0.1"
#define TARGET_PORT 9000
#define CONNECTIONS 50   // SAFE LIMIT

int main() {
    struct sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(TARGET_PORT);
    inet_pton(AF_INET, TARGET_IP, &server.sin_addr);

    for (int i = 0; i < CONNECTIONS; i++) {
        int sock = socket(AF_INET, SOCK_STREAM, 0);
        if (sock < 0) {
            perror("socket");
            break;
        }

        if (connect(sock, (struct sockaddr*)&server, sizeof(server)) == 0) {
            printf("Connected %d\n", i + 1);
        }

        sleep(1); // rate limit
    }

    return 0;
}
