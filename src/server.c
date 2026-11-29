#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <err.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define LISTEN_BACKLOG 50

void call_info(int fd);

int main(int argc, char** argv) {
    int server;
    char buffer[1024] = { 0 };
    // socket(int domain, int type, int protocol);
    server = socket(AF_INET, SOCK_STREAM, 0);
    if (server < 0) {
        printf("Error creating socket!\n");
        return 0;
    }

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);

    printf("server: %d\n", server);


    // int bind(int sockfd, const struct sockaddr *addr,
    //          socklen_t addrlen);
    printf("binding...\n");
    if (bind(server, (struct sockaddr *) &addr, sizeof(addr)) == -1) {
        err(EXIT_FAILURE, "bind");
    }

    printf("listening...\n");
    if (listen(server, LISTEN_BACKLOG) == -1) {
        close(server);
        err(EXIT_FAILURE, "listen");
    }

    // Handle incoming connections 

    for (;;) {
        // int accept(int sockfd, struct sockaddr *_Nullable restrict addr,
        //          socklen_t *_Nullable restrict addrlen);
        int client_fd = accept(server, NULL, NULL);
        call_info(client_fd);

        ssize_t valread = read(client_fd, buffer, 1024-1);
        printf("client[1]: %s\n", buffer);

        char* hello = "Hello back!\n";
        send(client_fd, hello, strlen(hello), 0);
    }


    if (close(server) == -1) {
        err(EXIT_FAILURE, "close");
    }


    return 0;
}

void call_info(int new_fd) {
    struct sockaddr_in addr;
    socklen_t addr_size = sizeof(struct sockaddr_in);

    
    printf("new_fd: %d\n", new_fd);

    int res = getpeername(new_fd, (struct sockaddr *) &addr, &addr_size);
    char* clientIp = malloc(sizeof(char)*20);
    strcpy(clientIp, inet_ntoa(addr.sin_addr));

    printf("IP: %s\n", clientIp);
}
