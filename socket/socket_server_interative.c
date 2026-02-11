#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUF_SIZE 1024

int main(void) {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[BUF_SIZE];

    /* 1. Create socket */
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket");
        exit(1);
    }

    /* 2. Prepare address */
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // 0.0.0.0
    server_addr.sin_port = htons(PORT);

    /* 3. Bind */
    if (bind(server_fd,
             (struct sockaddr *)&server_addr,
             sizeof(server_addr)) < 0) {
        perror("bind");
        close(server_fd);
        exit(1);
    }

    /* 4. Listen */
    if (listen(server_fd, 5) < 0) {
        perror("listen");
        close(server_fd);
        exit(1);
    }

    printf("Server listening on port %d...\n", PORT);

    /* 5. Iterative loop */
    while (1) {
        printf("\nWaiting for a client...\n");

        client_fd = accept(server_fd,
                           (struct sockaddr *)&client_addr,
                           &client_len);
        if (client_fd < 0) {
            perror("accept");
            continue;
        }

        printf("Client connected\n");

        /* 6. Handle client */
        memset(buffer, 0, BUF_SIZE);
        read(client_fd, buffer, BUF_SIZE - 1);
        printf("Received: %s\n", buffer);

        const char *reply = "Hello from iterative server!\n";
        write(client_fd, reply, strlen(reply));

        /* 7. Close client */
        close(client_fd);
        printf("Client disconnected\n");
    }

    close(server_fd);
    return 0;
}
