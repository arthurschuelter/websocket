#include <stdio.h>
#include <sys/socket.h>

#define PORT = 8080;

int main(int argc, char** argv) {
    int server_fd;
    
    // socket(int domain, int type, int protocol);
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        printf("Error creating socket!\n");
        return 0;
    }


    printf("server_fd: %d\n", server_fd);


    return 0;
}
