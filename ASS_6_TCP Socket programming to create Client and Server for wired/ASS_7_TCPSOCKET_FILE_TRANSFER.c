// server


#include <stdio.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main()
{
    int server_fd, client_fd;
    struct sockaddr_in server, client;
    char buffer[1024];
    ssize_t n;
    socklen_t len = sizeof(client);
    FILE *fp;

    // Create socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (server_fd < 0)
    {
        perror("Socket failed");
        return 1;
    }

    // Configure server
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(1234);

    // Bind socket
    if (bind(server_fd, (struct sockaddr *)&server,
             sizeof(server)) < 0)
    {
        perror("Bind failed");
        close(server_fd);
        return 1;
    }

    // Listen for client
    if (listen(server_fd, 5) < 0)
    {
        perror("Listen failed");
        close(server_fd);
        return 1;
    }

    printf("Server waiting for file...\n");

    // Accept client
    client_fd = accept(server_fd,
                       (struct sockaddr *)&client, &len);

    if (client_fd < 0)
    {
        perror("Accept failed");
        close(server_fd);
        return 1;
    }

    // Create received file
    fp = fopen("received_file.bin", "wb");

    if (fp == NULL)
    {
        perror("File creation failed");
        close(client_fd);
        close(server_fd);
        return 1;
    }

    // Receive file data
    while ((n = recv(client_fd, buffer, sizeof(buffer), 0)) > 0)
    {
        if (fwrite(buffer, 1, n, fp) != (size_t)n)
        {
            perror("File write failed");
            fclose(fp);
            close(client_fd);
            close(server_fd);
            return 1;
        }
    }

    if (n < 0)
    {
        perror("Receive failed");
        fclose(fp);
        close(client_fd);
        close(server_fd);
        return 1;
    }

    fclose(fp);
    close(client_fd);
    close(server_fd);

    printf("File received successfully: received_file.bin\n");

    return 0;
}


// client

#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main()
{
    int sockfd;
    struct sockaddr_in server;
    char filename[512];
    char buffer[1024];
    size_t n;
    FILE *fp;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0)
    {
        perror("Socket failed");
        return 1;
    }

    // Configure server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(1234);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    // Get file path
    printf("Enter file path: ");

    if (fgets(filename, sizeof(filename), stdin) == NULL)
    {
        close(sockfd);
        return 1;
    }

    filename[strcspn(filename, "\n")] = '\0';

    // Open file
    fp = fopen(filename, "rb");

    if (fp == NULL)
    {
        perror("File open failed");
        close(sockfd);
        return 1;
    }

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server,
                sizeof(server)) < 0)
    {
        perror("Connection failed");
        fclose(fp);
        close(sockfd);
        return 1;
    }

    // Send file data
    while ((n = fread(buffer, 1, sizeof(buffer), fp)) > 0)
    {
        size_t sent = 0;

        while (sent < n)
        {
            ssize_t k = send(sockfd, buffer + sent,
                             n - sent, 0);

            if (k <= 0)
            {
                perror("Send failed");
                fclose(fp);
                close(sockfd);
                return 1;
            }

            sent += k;
        }
    }

    if (ferror(fp))
    {
        perror("File read failed");
        fclose(fp);
        close(sockfd);
        return 1;
    }

    fclose(fp);

    // Notify server that sending is complete
    shutdown(sockfd, SHUT_WR);

    close(sockfd);

    printf("File sent successfully.\n");

    return 0;
}
