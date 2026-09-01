/*
 * 7.6 Continuous Message Exchange - Server
 *
 * Aim: continuously exchange keyboard-typed messages with the
 *      client. The session ends the moment either side sends "exit".
 *
 * Design notes: the loop alternates receive-then-reply on the server
 *      (mirrored by send-then-receive on the client, see the client's
 *      comment), so both sides take turns rather than talking over
 *      each other. Since UDP keeps no per-client state between
 *      datagrams, the server re-learns the client's address from
 *      cliaddr on every recvfrom() call, it happens to be the same
 *      client each time here, but the server has no built-in way to
 *      know that.
 *
 * Run:    ./server 8080
 * Output: UDP server listening on port 8080
 *         Client: hi
 *         You: hello back
 *         Client: how are you
 *         You: exit
 *         Session ended.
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

    for (;;) {
        socklen_t len = sizeof(cliaddr);
        ssize_t n = recvfrom(sockfd, buffer, sizeof(buffer) - 1, 0,
                              (struct sockaddr *)&cliaddr, &len);
        if (n < 0) {
            perror("recvfrom failed");
            break;
        }
        buffer[n] = '\0';
        printf("Client: %s\n", buffer);

        if (strcmp(buffer, "exit") == 0) {
            printf("Client ended the session.\n");
            break;
        }

        printf("You: ");
        fflush(stdout);
        if (fgets(reply, sizeof(reply), stdin) == NULL) {
            strcpy(reply, "exit");
        }
        reply[strcspn(reply, "\n")] = '\0';

        if (sendto(sockfd, reply, strlen(reply), 0,
                   (const struct sockaddr *)&cliaddr, len) < 0) {
            perror("sendto failed");
            break;
        }

        if (strcmp(reply, "exit") == 0) {
            printf("Session ended.\n");
            break;
        }
    }

    close(sockfd);
    return 0;
}
