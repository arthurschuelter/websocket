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
    int status, client_fd;

    if ((client_fd = socket(AF_INET, SOCK_STREAM, 0))< 0) {
        err(EXIT_FAILURE, "Error creating client socket\n");
        return 0;
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);

 
    if (status = connect(client_fd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        err(EXIT_FAILURE, "Couldn't connect to server \n");
        return 0;
    }

    // char* message = "Hello from client\n";
    char message[1024];
    printf(" > ");
    if (scanf("%s", message) <= 0) {
        err(EXIT_FAILURE, "couldn't get client message");
    }
    send(client_fd, message, strlen(message), 0);
    printf("Message sent!\n");
 
    char buffer[1024];
    ssize_t valread = read(client_fd, buffer, 1024 - 1);
    printf("%s\n", buffer);


    return 0;
}
