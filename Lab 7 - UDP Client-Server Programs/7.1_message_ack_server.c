/*
 * 7.1 Message Exchange with Acknowledgment - Server
 *
 * Aim: receive one message typed by the client and send back a
 *      keyboard-typed acknowledgment.
 *
 * Design notes: UDP has no connect()/accept(), so the server binds
 *      and waits directly on recvfrom(). The client's address is
 *      learned from recvfrom()'s output parameter, that's the only
 *      way a UDP server knows who to reply to.
 *
 * Run:    ./server 8080
 * Output: UDP server listening on port 8080
 *         Client: hi there
 *         Type an acknowledgment to send back: got it, thanks
 *         Acknowledgment sent.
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

    char ack[BUFFER_SIZE];
    printf("Type an acknowledgment to send back: ");
    fflush(stdout);
    if (fgets(ack, sizeof(ack), stdin) == NULL) {
        ack[0] = '\0';
    }
    ack[strcspn(ack, "\n")] = '\0';

    if (sendto(sockfd, ack, strlen(ack), 0,
               (const struct sockaddr *)&cliaddr, len) < 0) {
        perror("sendto failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }
    printf("Acknowledgment sent.\n");

    close(sockfd);
    return 0;
}
