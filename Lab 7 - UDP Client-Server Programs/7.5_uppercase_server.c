/*
 * 7.5 Uppercase Conversion Service - Server
 *
 * Aim: receive a string from the client, convert it to uppercase,
 *      and send the modified string back.
 *
 * Design notes: each byte is passed through toupper() in place.
 *      Reading each byte as unsigned char before the call avoids
 *      undefined behavior from a negative char value on bytes >= 128
 *      (same technique as Lab 4's 4.5_uppercase).
 *
 * Run:    ./server 8080
 * Output: UDP server listening on port 8080
 *         Client: hello world
 *         Uppercase sent: HELLO WORLD
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024
#define DEFAULT_PORT 8080

int main(int argc, char *argv[]) {
    int port = (argc >= 2) ? atoi(argv[1]) : DEFAULT_PORT;

    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in servaddr, cliaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    memset(&cliaddr, 0, sizeof(cliaddr));

    servaddr.sin_family      = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port        = htons((uint16_t)port);

    if (bind(sockfd, (const struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    printf("UDP server listening on port %d\n", port);

    char buffer[BUFFER_SIZE];
    socklen_t len = sizeof(cliaddr);

    ssize_t n = recvfrom(sockfd, buffer, sizeof(buffer) - 1, 0,
                          (struct sockaddr *)&cliaddr, &len);
    if (n < 0) {
        perror("recvfrom failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }
    buffer[n] = '\0';
    printf("Client: %s\n", buffer);

    for (ssize_t i = 0; i < n; i++) {
        buffer[i] = (char)toupper((unsigned char)buffer[i]);
    }

    if (sendto(sockfd, buffer, (size_t)n, 0,
               (const struct sockaddr *)&cliaddr, len) < 0) {
        perror("sendto failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }
    printf("Uppercase sent: %s\n", buffer);

    close(sockfd);
    return 0;
}
