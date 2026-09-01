/*
 * 7.4 Even/Odd Checker - Client
 *
 * Aim: take an integer from the keyboard, send it to the server, and
 *      display whether it's even or odd.
 *
 * Run:    ./client 127.0.0.1 8080
 * Output: Enter an integer: 17
 *         Number sent.
 *         Result: 17 is Odd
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

    char line[64];
    long value;
    printf("Enter an integer: ");
    fflush(stdout);
    if (fgets(line, sizeof(line), stdin) == NULL || sscanf(line, "%ld", &value) != 1) {
        fprintf(stderr, "invalid integer\n");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    char message[BUFFER_SIZE];
    snprintf(message, sizeof(message), "%ld", value);

    if (sendto(sockfd, message, strlen(message), 0,
               (const struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("sendto failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }
    printf("Number sent.\n");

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
    printf("Result: %s\n", buffer);

    close(sockfd);
    return 0;
}
