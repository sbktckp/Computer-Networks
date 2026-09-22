/*
 * 8.1 UDP Calculator - Client
 *
 * Aim: take two integers and an operator from the keyboard, send them
 *      to the server as one datagram, and display the result or error
 *      message the server sends back.
 *
 * Build:  Winsock on Windows, BSD sockets everywhere else (see the
 *         #ifdef _WIN32 block below).
 * Run:    ./client 127.0.0.1 9080
 * Output: Enter first integer: 25
 *         Enter second integer: 5
 *         Enter operator: /
 *         Sending request to server...
 *         Result received from server: 5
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
#define DEFAULT_IP "127.0.0.1"
#define DEFAULT_PORT 9080

int main(int argc, char *argv[]) {
    const char *server_ip = (argc >= 2) ? argv[1] : DEFAULT_IP;
    int port = (argc >= 3) ? atoi(argv[2]) : DEFAULT_PORT;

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
    servaddr.sin_family = AF_INET;
    servaddr.sin_port   = htons((uint16_t)port);

    /* inet_addr (not the newer inet_pton) so this links against both old
     * and new Winsock import libraries as well as glibc/BSD libc; fine
     * here since the client only ever connects to an IPv4 address. */
    servaddr.sin_addr.s_addr = inet_addr(server_ip);
    if (servaddr.sin_addr.s_addr == INADDR_NONE) {
        fprintf(stderr, "invalid server address: %s\n", server_ip);
        closesocket(sockfd);
        exit(EXIT_FAILURE);
    }

    long a, b;
    char op;
    char line[64];

    printf("Enter first integer: ");
    fflush(stdout);
    if (fgets(line, sizeof(line), stdin) == NULL || sscanf(line, "%ld", &a) != 1) {
        fprintf(stderr, "invalid integer\n");
        closesocket(sockfd);
        exit(EXIT_FAILURE);
    }

    printf("Enter second integer: ");
    fflush(stdout);
    if (fgets(line, sizeof(line), stdin) == NULL || sscanf(line, "%ld", &b) != 1) {
        fprintf(stderr, "invalid integer\n");
        closesocket(sockfd);
        exit(EXIT_FAILURE);
    }

    printf("Enter operator: ");
    fflush(stdout);
    if (fgets(line, sizeof(line), stdin) == NULL || sscanf(line, " %c", &op) != 1) {
        fprintf(stderr, "invalid operator\n");
        closesocket(sockfd);
        exit(EXIT_FAILURE);
    }

    char message[BUFFER_SIZE];
    snprintf(message, sizeof(message), "%ld %c %ld", a, op, b);

    printf("Sending request to server...\n");
    fflush(stdout);

    if (sendto(sockfd, message, (int)strlen(message), 0,
               (const struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("sendto failed");
        closesocket(sockfd);
        exit(EXIT_FAILURE);
    }

    char buffer[BUFFER_SIZE];
    socklen_t len = sizeof(servaddr);
    int n = (int)recvfrom(sockfd, buffer, sizeof(buffer) - 1, 0,
                           (struct sockaddr *)&servaddr, &len);
    if (n < 0) {
        perror("recvfrom failed");
        closesocket(sockfd);
        exit(EXIT_FAILURE);
    }
    buffer[n] = '\0';

    printf("Result received from server: %s\n", buffer);

    closesocket(sockfd);
#ifdef _WIN32
    WSACleanup();
#endif
    return 0;
}
