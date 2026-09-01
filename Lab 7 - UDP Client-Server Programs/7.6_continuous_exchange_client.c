/*
 * 7.6 Continuous Message Exchange - Client
 *
 * Aim: continuously exchange keyboard-typed messages with the
 *      server. The session ends the moment either side sends "exit".
 *
 * Design notes: send-then-receive on the client mirrors
 *      receive-then-reply on the server, so the two sides take turns:
 *      client speaks first each round, server replies, repeat. Typing
 *      "exit" ends the client's own loop immediately (no need to wait
 *      for a reply), and also tells the server to stop.
 *
 * Run:    ./client 127.0.0.1 8080
 * Output: You: hi
 *         Server: hello back
 *         You: how are you
 *         Server: doing well
 *         You: exit
 *         Session ended.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024
#define DEFAULT_IP "127.0.0.1"
#define DEFAULT_PORT 8080

int main(int argc, char *argv[]) {
    const char *server_ip = (argc >= 2) ? argv[1] : DEFAULT_IP;
    int port = (argc >= 3) ? atoi(argv[2]) : DEFAULT_PORT;

    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port   = htons((uint16_t)port);

    if (inet_pton(AF_INET, server_ip, &servaddr.sin_addr) <= 0) {
        fprintf(stderr, "invalid server address: %s\n", server_ip);
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    char message[BUFFER_SIZE];
    char buffer[BUFFER_SIZE];

    for (;;) {
        printf("You: ");
        fflush(stdout);
        if (fgets(message, sizeof(message), stdin) == NULL) {
            strcpy(message, "exit");
        }
        message[strcspn(message, "\n")] = '\0';

        if (sendto(sockfd, message, strlen(message), 0,
                   (const struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
            perror("sendto failed");
            break;
        }

        if (strcmp(message, "exit") == 0) {
            printf("Session ended.\n");
            break;
        }

        socklen_t len = sizeof(servaddr);
        ssize_t n = recvfrom(sockfd, buffer, sizeof(buffer) - 1, 0,
                              (struct sockaddr *)&servaddr, &len);
        if (n < 0) {
            perror("recvfrom failed");
            break;
        }
        buffer[n] = '\0';
        printf("Server: %s\n", buffer);

        if (strcmp(buffer, "exit") == 0) {
            printf("Server ended the session.\n");
            break;
        }
    }

    close(sockfd);
    return 0;
}
