/*
 * 8.1 UDP Calculator - Server
 *
 * Aim: receive two integers and an operator from a client, perform the
 *      requested arithmetic, print the client's address and the result,
 *      and send the result (or an error message) back over UDP. The
 *      server loops forever, so it serves any number of clients, one
 *      request at a time, without restarting.
 *
 * Design notes: the client sends one datagram formatted as
 *      "<int1> <op> <int2>" (e.g. "25 / 5"), which recvfrom() always
 *      hands back as a single complete message, so no framing scheme is
 *      needed (see Lab 4's README on why TCP needs one and UDP
 *      doesn't). Division by zero and unsupported operators are caught
 *      and reported back as text instead of crashing the server, and
 *      the loop keeps going afterwards so one bad request from one
 *      client doesn't stop it from serving the next.
 *
 * Build:  Winsock on Windows, BSD sockets everywhere else (see the
 *         #ifdef _WIN32 block below).
 * Run:    ./server 9080
 * Output: UDP Calculator Server Started...
 *         Listening on port 9080
 *
 *         Client IP Address: 127.0.0.1
 *         First Integer: 25
 *         Second Integer: 5
 *         Operator: /
 *         Result: 5
 *         Waiting for next client request...
 */
#ifdef _WIN32
#  include <winsock2.h>
#  include <ws2tcpip.h>
#  pragma comment(lib, "ws2_32.lib")
   typedef int socklen_t;
#else
#  include <unistd.h>
#  include <arpa/inet.h>
#  include <sys/socket.h>
#  include <netinet/in.h>
#  define closesocket close
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define BUFFER_SIZE 1024
#define DEFAULT_PORT 9080

int main(int argc, char *argv[]) {
    int port = (argc >= 2) ? atoi(argv[1]) : DEFAULT_PORT;

#ifdef _WIN32
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        fprintf(stderr, "WSAStartup failed\n");
        exit(EXIT_FAILURE);
    }
#endif

    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));

    servaddr.sin_family      = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port        = htons((uint16_t)port);

    if (bind(sockfd, (const struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind failed");
        closesocket(sockfd);
        exit(EXIT_FAILURE);
    }

    printf("UDP Calculator Server Started...\n");
    printf("Listening on port %d\n\n", port);
    fflush(stdout);

    char buffer[BUFFER_SIZE];
    char reply[BUFFER_SIZE];

    /* Serve clients one request at a time, forever. Ctrl+C to stop. */
    for (;;) {
        struct sockaddr_in from;
        memset(&from, 0, sizeof(from));
        socklen_t len = sizeof(from);

        int n = (int)recvfrom(sockfd, buffer, sizeof(buffer) - 1, 0,
                               (struct sockaddr *)&from, &len);
        if (n < 0) {
            perror("recvfrom failed");
            continue;
        }
        buffer[n] = '\0';

        /* inet_ntoa (not the newer inet_ntop) so this links against both
         * old and new Winsock import libraries as well as glibc/BSD libc;
         * fine here since the server only ever deals in IPv4. */
        const char *client_ip = inet_ntoa(from.sin_addr);

        long a, b, result = 0;
        char op;
        int ok = (sscanf(buffer, "%ld %c %ld", &a, &op, &b) == 3);

        printf("Client IP Address: %s\n", client_ip);

        if (!ok) {
            snprintf(reply, sizeof(reply), "Error: invalid request format");
            printf("Invalid request: \"%s\"\n", buffer);
        } else {
            printf("First Integer: %ld\n", a);
            printf("Second Integer: %ld\n", b);
            printf("Operator: %c\n", op);

            int valid = 1;
            switch (op) {
                case '+': result = a + b; break;
                case '-': result = a - b; break;
                case '*': result = a * b; break;
                case '/':
                    if (b == 0) {
                        valid = 0;
                        snprintf(reply, sizeof(reply), "Error: division by zero");
                    } else {
                        result = a / b;
                    }
                    break;
                default:
                    valid = 0;
                    snprintf(reply, sizeof(reply), "Error: unsupported operator '%c'", op);
            }

            if (valid) {
                snprintf(reply, sizeof(reply), "%ld", result);
                printf("Result: %s\n", reply);
            } else {
                printf("%s\n", reply);
            }
        }

        if (sendto(sockfd, reply, (int)strlen(reply), 0,
                   (const struct sockaddr *)&from, len) < 0) {
            perror("sendto failed");
        }

        printf("Waiting for next client request...\n\n");
        fflush(stdout);
    }

    closesocket(sockfd);
#ifdef _WIN32
    WSACleanup();
#endif
    return 0;
}
