#include <sys/socket.h>
#include <netinet/in.h>

// Step 1: Obtain a socket handle
int fd = socket(AF_INET, SOCK_STREAM, 0);

// Step 2: Set socket options
int val = 1;
int setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &val, sizeof(val));

struct sockaddr_in {
    uint16_t       sin_family; // AF_INET
    uint16_t       sin_port;   // port in big-endian
    struct in_addr sin_addr;   // IPv4
};

struct in_addr {
    uint32_t       s_addr;     // IPv4 in big-endian
};

// Step 3: Bind to an address
struct sockaddr_in addr {};
addr.sin_family = AF_INET;
addr.sin_port = htons(1234);        // port
addr.sin_addr.s_addr = htonl(0);    // wildcard IP 0.0.0.0
int rv = bind(fd, (const struct sockaddr *)& addr, sizeof(addr));
if(rv) { die("bind()"); 


// Step 4: Listen
rv = listen(fd, SOMAXCONN);
if (rv) { die("listen()"); }