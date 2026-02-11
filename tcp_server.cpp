#include <sys/socket.h>
#include <netinet/in.h>
//#include <stdint.h>     // uint8_t, uint16_t, uint32_t
#include <unistd.h>     // read, write, close
#include <cstring>
#include <cstdio>
#include <cstdlib>
/*
struct in_addr {
    uint32_t       s_addr;     // IPv4 in big-endian
};

struct sockaddr_in {
    uint16_t       sin_family; // AF_INET
    uint16_t       sin_port;   // port in big-endian
    struct in_addr sin_addr;   // IPv4
};

// for IPv6 use sockaddr_in6
struct in6_addr {
    uint8_t         s6_addr[16];   // IPv6
};

struct sockaddr_in6 {
    uint16_t        sin6_family;   // AF_INET6
    uint16_t        sin6_port;     // port in big-endian
    uint32_t        sin6_flowinfo; // ignore
    struct in6_addr sin6_addr;     // IPv6
    uint32_t        sin6_scope_id; // ignore
};
*/
void msg(const char* s) { perror(s); }
void die(const char* s) { perror(s); exit(1); }

// Step 6: Read & write
static void do_something(int connfd) {
    char rbuf[64] = {};
    ssize_t n = read(connfd, rbuf, sizeof(rbuf) - 1);
    if (n < 0) {
        msg("read() error");
        return;
    }
    printf("client says: %s\n", rbuf);

    char wbuf[] = "world";
    write(connfd, wbuf, strlen(wbuf));
}


int main() {
    // Step 1: Obtain a socket handle
    int fd = socket(AF_INET, SOCK_STREAM, 0);

    // Step 2: Set socket options
    int enable = 1;
    setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &enable, sizeof(enable));

    // Step 3: Bind to an address
    struct sockaddr_in addr {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(1234);        // port
    addr.sin_addr.s_addr = htonl(0);    // wildcard IP 0.0.0.0
    int rv = bind(fd, (const struct sockaddr *)& addr, sizeof(addr));   // struct sockaddr_in and struct sockaddr_in6 have different sizes, so the struct size (addrlen) is needed.
    if (rv) { die("bind()"); } 

    // Step 4: Listen
    rv = listen(fd, SOMAXCONN);     // socket is usually created here. The OS will automatically handle TCP handshakes and place established connections in a queue.
    if (rv) { die("listen()"); }

    // Step 5: Accept connections
    while (true) {
        //accept
        struct sockaddr_in client_addr {};
        socklen_t addrlen = sizeof(client_addr);
        int connfd = accept(fd, (struct sockaddr *)&client_addr, &addrlen);
        if (connfd < 0) {
            continue;   // error
        }
        do_something(connfd);
        close(connfd);
    }

    return 0;
}