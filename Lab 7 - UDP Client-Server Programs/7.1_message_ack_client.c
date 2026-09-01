/*
 * 7.1 Message Exchange with Acknowledgment - Client
 *
 * Aim: send one keyboard-typed message to the server and display the
 *      acknowledgment it sends back.
 *
 * Design notes: sendto() names the destination explicitly since UDP
 *      sockets aren't tied to one peer the way connect()-ed TCP
 *      sockets are; every send call restates who it's for.
 *
 * Run:    ./client 127.0.0.1 8080
 * Output: Type a message to send: hi there
 *         Message sent.
 *         Server: got it, thanks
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
    printf("Type a message to send: ");
    fflush(stdout);
    if (fgets(message, sizeof(message), stdin) == NULL) {
        message[0] = '\0';
    }
    message[strcspn(message, "\n")] = '\0';

    if (sendto(sockfd, message, strlen(message), 0,
               (const struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("sendto failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }
    printf("Message sent.\n");

    char buffer[BUFFER_SIZE];
    socklen_t len = sizeof(servaddr);
    ssize_t n = recvfrom(sockfd, buffer, sizeof(buffer) - 1, 0,
                          (struct sockaddr *)&servaddr, &len);
    if (n < 0) {
        perror("recvfrom failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }
    buffer[n] = '\0';
    printf("Server: %s\n", buffer);

    close(sockfd);
    return 0;
}
