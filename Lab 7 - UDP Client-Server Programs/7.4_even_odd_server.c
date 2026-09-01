/*
 * 7.4 Even/Odd Checker - Server
 *
 * Aim: receive an integer from the client and report whether it is
 *      even or odd.
 *
 * Run:    ./server 8080
 * Output: UDP server listening on port 8080
 *         Client: 17
 *         Result sent: 17 is Odd
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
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
    char reply[BUFFER_SIZE];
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

    long value;
    if (sscanf(buffer, "%ld", &value) != 1) {
        snprintf(reply, sizeof(reply), "Error: invalid integer");
    } else {
        snprintf(reply, sizeof(reply), "%ld is %s", value,
                 (value % 2 == 0) ? "Even" : "Odd");
    }

    if (sendto(sockfd, reply, strlen(reply), 0,
               (const struct sockaddr *)&cliaddr, len) < 0) {
        perror("sendto failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }
    printf("Result sent: %s\n", reply);

    close(sockfd);
    return 0;
}
