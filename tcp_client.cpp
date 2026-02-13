#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <errno.h>
#include <cstring>
#include <cstdio>
#include <cstdlib>

static void die(const char *msg) {
    int err = errno;
    fprintf(stderr, "[%d] %s\n", err, msg);
    abort();
}

int main() {
    // create socket descriptor
    int fd = socket(AF_INET, SOCK_STREAM, 0);

    // set address
    struct sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_port = ntohs(1234);
    addr.sin_addr.s_addr = ntohl(INADDR_LOOPBACK);  // 127.0.0.1

    // create connection socket
    int rv = connect(fd, (const struct sockaddr *)&addr, sizeof(addr));
    if (rv) { die("connect"); }

    // send|write and recieve|read messages
    char msg[] = "hello";
    write(fd, msg, strlen(msg));

    char rbuf[64] = {};
    ssize_t n =  read(fd, rbuf, sizeof(rbuf));
    if (n < 0) { die("read"); }
    printf("server says: %s\n", rbuf);
    close(fd);

    return 0;
}
