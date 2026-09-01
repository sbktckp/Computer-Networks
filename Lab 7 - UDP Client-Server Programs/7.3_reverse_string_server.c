/*
 * 7.3 String Reversal Service - Server
 *
 * Aim: receive a string from the client, reverse it, and send the
 *      reversed string back.
 *
 * Design notes: an in-place two-pointer swap, one index walking in
 *      from the start of the buffer, one from the end, meeting in
 *      the middle. This needs exactly n/2 swaps rather than n, since
 *      swapping past the midpoint would just undo the first half of
 *      the work (same technique as Lab 4's 4.6_reverse_string).
 *
 * Run:    ./server 8080
 * Output: UDP server listening on port 8080
 *         Client: hello
 *         Reversed sent: olleh
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024
#define DEFAULT_PORT 8080

static void reverse_in_place(char *s, size_t n) {
    size_t i = 0, j = n - 1;
    while (i < j) {
        char tmp = s[i];
        s[i] = s[j];
        s[j] = tmp;
        i++;
        j--;
    }
}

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

    if (n > 0) {
        reverse_in_place(buffer, (size_t)n);
    }

    if (sendto(sockfd, buffer, (size_t)n, 0,
               (const struct sockaddr *)&cliaddr, len) < 0) {
        perror("sendto failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }
    printf("Reversed sent: %s\n", buffer);

    close(sockfd);
    return 0;
}
