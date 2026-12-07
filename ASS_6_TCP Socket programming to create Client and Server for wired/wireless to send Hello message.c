// server 


#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main()
{
    int server_fd, client_fd;
    struct sockaddr_in server, client;
    char buffer[1024];
    socklen_t addr_len = sizeof(client);

    // Create socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (server_fd < 0)
    {
        perror("Socket creation failed");
        return 1;
    }

    // Configure server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(1234);

    // Bind socket
    if (bind(server_fd, (struct sockaddr *)&server, sizeof(server)) < 0)
    {
        perror("Bind failed");
        close(server_fd);
        return 1;
    }

    // Listen for clients
    if (listen(server_fd, 5) < 0)
    {
        perror("Listen failed");
        close(server_fd);
        return 1;
    }

    printf("Server waiting for client...\n");

    // Accept client connection
    client_fd = accept(server_fd, (struct sockaddr *)&client, &addr_len);

    if (client_fd < 0)
    {
        perror("Accept failed");
        close(server_fd);
        return 1;
    }

    // Receive message
    memset(buffer, 0, sizeof(buffer));
    read(client_fd, buffer, sizeof(buffer) - 1);

    printf("Message from client: %s\n", buffer);

    // Send message back
    write(client_fd, buffer, strlen(buffer));

    close(client_fd);
    close(server_fd);

    return 0;
}



// clients

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main()
{
    int sockfd;
    struct sockaddr_in server;
    char buffer[1024] = "Hello";

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0)
    {
        perror("Socket creation failed");
        return 1;
    }

    // Configure server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(1234);

    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0)
    {
        perror("Connection failed");
        close(sockfd);
        return 1;
    }

    // Send message
    write(sockfd, buffer, strlen(buffer));

    // Receive reply
    memset(buffer, 0, sizeof(buffer));
    read(sockfd, buffer, sizeof(buffer) - 1);

    printf("Message from server: %s\n", buffer);

    close(sockfd);

    return 0;
}
