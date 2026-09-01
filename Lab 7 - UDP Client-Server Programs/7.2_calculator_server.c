/*
 * 7.2 Simple Calculator - Server
 *
 * Aim: receive two numbers and an operator from the client, perform
 *      the operation, and return the result.
 *
 * Design notes: the client sends one datagram formatted as
 *      "<num1> <op> <num2>" (e.g. "12 + 5"), so the server can parse
 *      it with a single sscanf() instead of inventing a framing
 *      scheme, each UDP datagram already arrives as one complete
 *      message (see Lab 4's README on why TCP needs framing and UDP
 *      doesn't). Division by zero is reported back as text rather
 *      than crashing the server.
 *
 * Run:    ./server 8080
 * Output: UDP server listening on port 8080
 *         Client: 12 + 5
 *         Result sent: 17.00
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

    double a, b, result;
    char op;
    if (sscanf(buffer, "%lf %c %lf", &a, &op, &b) != 3) {
        snprintf(reply, sizeof(reply), "Error: invalid request format");
    } else {
        switch (op) {
            case '+': result = a + b; snprintf(reply, sizeof(reply), "%.2f", result); break;
            case '-': result = a - b; snprintf(reply, sizeof(reply), "%.2f", result); break;
            case '*': result = a * b; snprintf(reply, sizeof(reply), "%.2f", result); break;
            case '/':
                if (b == 0) {
                    snprintf(reply, sizeof(reply), "Error: division by zero");
                } else {
                    result = a / b;
                    snprintf(reply, sizeof(reply), "%.2f", result);
                }
                break;
            default:
                snprintf(reply, sizeof(reply), "Error: unsupported operator '%c'", op);
        }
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
