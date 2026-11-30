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

enum Color {
    RED,
    BLU,
    GRE,
    // YLW,
    // BLK,
    // WHT
};

void call_info(int fd, char* user_name);
char* text_color(char* text, enum Color color);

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
    printf("%s\n", text_color("binding...", GRE));
    if (bind(server, (struct sockaddr *) &addr, sizeof(addr)) == -1) {
        err(EXIT_FAILURE, "bind");
    }

    printf("%s\n", text_color("listening...", GRE));
    if (listen(server, LISTEN_BACKLOG) == -1) {
        close(server);
        err(EXIT_FAILURE, "listen");
    }

    // Handle incoming connections 

    for (;;) {
        // int accept(int sockfd, struct sockaddr *_Nullable restrict addr,
        //          socklen_t *_Nullable restrict addrlen);
        int client_fd = accept(server, NULL, NULL);
        char user_name[32];
        read(client_fd, user_name, 32);
        // call_info(client_fd, user_name);

        printf("%s entered the chat\n", text_color(user_name, GRE));

        while (strcmp(buffer, ":q") != 0) {
            ssize_t valread = read(client_fd, buffer, 1024-1);
            buffer[valread] = '\0';

            if (strcmp(buffer, ":q") == 0) {
                printf("%s exited\n", text_color(user_name, RED));
                break;
            }
            printf("%s: %s\n", text_color(user_name, BLU), buffer);
        }
        close(client_fd);
        buffer[0] = '\0';

    }


    if (close(server) == -1) {
        err(EXIT_FAILURE, "close");
    }


    return 0;
}

void call_info(int new_fd, char* user_name) {
    struct sockaddr_in addr;
    socklen_t addr_size = sizeof(struct sockaddr_in);

    
    printf("new_fd: %d\n", new_fd);

    int res = getpeername(new_fd, (struct sockaddr *) &addr, &addr_size);
    char* clientIp = malloc(sizeof(char)*20);
    strcpy(clientIp, inet_ntoa(addr.sin_addr));

    printf("User: %s\n", user_name);
    printf("IP: %s\n", clientIp);
}

char* text_color(char* text, enum Color color) {
    const char* reset = "\x1b[0m";
    const char* col;

    switch (color) {
        case RED:   col = "\x1b[31m"; break;
        case GRE:   col = "\x1b[32m"; break;
        case BLU:   col = "\x1b[34m"; break;
        default:    col = "";         break;
    }

    size_t size = strlen(col) + strlen(text) + strlen(reset) + 1;

    char* res = malloc(size);
    snprintf(res, size, "%s%s%s", col, text, reset);

    return res;
}
