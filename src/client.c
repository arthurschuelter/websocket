#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <err.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(void) {

    // printf(" > client.c\n");
    int client_fd;

    if ((client_fd = socket(AF_INET, SOCK_STREAM, 0))< 0) {
        err(EXIT_FAILURE, "Error creating client socket\n");
        return 0;
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
 
    if (connect(client_fd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        err(EXIT_FAILURE, "Couldn't connect to server \n");
        return 0;
    }

    char user_name[32];
    printf("Choose your user name: ");
    if (fgets(user_name, sizeof user_name, stdin) == NULL) {
        err(EXIT_FAILURE, "error on user name");
    }
    user_name[strcspn(user_name, "\n")] = '\0';

    send(client_fd, user_name, 32, 0);

    // char* message = "Hello from client\n";
    char message[1024];
    while(strcmp(message, ":q") != 0) {
        strcpy(message, "");
        printf(" > ");
        if (fgets(message, sizeof message, stdin) == NULL) {
            err(EXIT_FAILURE, "couldn't get client message");
        }
        message[strcspn(message, "\n")] = '\0';
        send(client_fd, message, strlen(message), 0);

        // char buffer[1024];
        // ssize_t valread = read(client_fd, buffer, 1024 - 1);
        // printf("%s\n", buffer);
    }

    return 0;
}
