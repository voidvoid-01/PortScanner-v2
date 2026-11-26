#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>


void AllPortTest(const char *ip);
void SinglePortTest(const char *ip, int port);
void RangeOfPortsTest(const char *ip, int start, int end);


int scan_port(const char *ip, int port) {
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd == -1) { perror("socket"); return -1; }

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port   = htons(port);
    if (inet_pton(AF_INET, ip, &addr.sin_addr) != 1) {
        close(fd);
        return -1;
    }

    int r = connect(fd, (struct sockaddr *)&addr, sizeof(addr));
    close(fd);
    return (r == 0) ? 1 : 0;
}

void AllPortTest(const char *ip) {
    for (int p = 1; p <= 65535; p++) {
        int r = scan_port(ip, p);
        if (r == 1) printf("port %d on %s: OPEN\n", p, ip);
    }
}

void SinglePortTest(const char *ip, int port) {
    int r = scan_port(ip, port);
    if (r == 1)      printf("port %d on %s: OPEN\n", port, ip);
    else if (r == 0) printf("port %d on %s: closed\n", port, ip);
    else             printf("error scanning %s:%d\n", ip, port);
}

void RangeOfPortsTest(const char *ip, int start, int end) {
    if (start > end) {
        printf("error: start (%d) > end (%d)\n", start, end);
        return;
    }
    for (int p = start; p <= end; p++) {
        int r = scan_port(ip, p);
        if (r == 1) printf("port %d on %s: OPEN\n", p, ip);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Port Scanner — scans TCP ports on a given IP.\n\n");
        printf("Usage:\n");
        printf("  %s <ip>                    scan ALL ports (1-65535)\n", argv[0]);
        printf("  %s <ip> <port>             scan ONE port\n", argv[0]);
        printf("  %s <ip> <start> <end>      scan a RANGE of ports\n", argv[0]);
        printf("\nExamples:\n");
        printf("  %s 127.0.0.1 8080          # is port 8080 open?\n", argv[0]);
        printf("  %s 127.0.0.1 1 1024        # scan common ports\n", argv[0]);
        printf("  %s 127.0.0.1               # scan everything (slow)\n", argv[0]);
        printf("\nOnly scan IPs you own or have permission to scan.\n");
        return 1;
    }

    const char *ip = argv[1];

    if (argc == 2) {
        AllPortTest(ip);
    } else if (argc == 3) {
        SinglePortTest(ip, atoi(argv[2]));
    } else if (argc == 4) {
        RangeOfPortsTest(ip, atoi(argv[2]), atoi(argv[3]));
    } else {
        printf("too many arguments. try '%s' for usage\n", argv[0]);
        return 1;
    }

    return 0;
}