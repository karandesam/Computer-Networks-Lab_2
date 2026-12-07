// server


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int sockfd;
    char buffer[1024];
    struct sockaddr_in server, client;
    socklen_t len = sizeof(client);

    // Create UDP socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    if (sockfd < 0)
    {
        perror("socket");
        return 1;
    }

    // Configure server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(1234);
    server.sin_addr.s_addr = INADDR_ANY;

    // Bind socket
    if (bind(sockfd, (struct sockaddr *)&server,
             sizeof(server)) < 0)
    {
        perror("bind");
        close(sockfd);
        return 1;
    }

    // Open file for writing
    FILE *fp = fopen("received_file.txt", "wb");

    if (fp == NULL)
    {
        perror("fopen");
        close(sockfd);
        return 1;
    }

    printf("Waiting for file...\n");

    // Receive file data
    while (1)
    {
        int n = recvfrom(sockfd, buffer, sizeof(buffer), 0,
                         (struct sockaddr *)&client, &len);

        if (n < 0)
        {
            perror("recvfrom");
            break;
        }

        // Check end marker
        if (n == 3 && memcmp(buffer, "END", 3) == 0)
            break;

        // Write received data into file
        if (fwrite(buffer, 1, n, fp) != (size_t)n)
        {
            perror("fwrite");
            break;
        }
    }

    fclose(fp);

    printf("File received. Saved as received_file.txt\n");

    close(sockfd);
    return 0;
}

// client

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main(int argc, char *argv[])
{
    int sockfd;
    char buffer[1024];
    struct sockaddr_in server;

    // Check command-line arguments
    if (argc != 3)
    {
        printf("Usage: ./client <server_ip> <filename>\n");
        return 1;
    }

    // Create UDP socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    if (sockfd < 0)
    {
        perror("socket");
        return 1;
    }

    // Configure server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(1234);

    if (inet_pton(AF_INET, argv[1], &server.sin_addr) != 1)
    {
        printf("Invalid server IP address\n");
        close(sockfd);
        return 1;
    }

    // Open file for reading
    FILE *fp = fopen(argv[2], "rb");

    if (fp == NULL)
    {
        perror("fopen");
        close(sockfd);
        return 1;
    }

    int n;

    // Read file and send data
    while ((n = fread(buffer, 1, sizeof(buffer), fp)) > 0)
    {
        if (sendto(sockfd, buffer, n, 0,
                   (struct sockaddr *)&server,
                   sizeof(server)) < 0)
        {
            perror("sendto");
            fclose(fp);
            close(sockfd);
            return 1;
        }
    }

    // Send end marker
    sendto(sockfd, "END", 3, 0,
           (struct sockaddr *)&server, sizeof(server));

    printf("File sent successfully.\n");

    fclose(fp);
    close(sockfd);

    return 0;
}
