// server

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main()
{
    int sockfd;
    char buffer[100];
    struct sockaddr_in server, client;
    socklen_t len = sizeof(client);

    // Create UDP socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    if (sockfd < 0)
    {
        perror("Socket failed");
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
        perror("Bind failed");
        close(sockfd);
        return 1;
    }

    printf("UDP Calculator Server Started...\n");

    while (1)
    {
        // Receive calculation from client
        int n = recvfrom(sockfd, buffer, sizeof(buffer) - 1, 0,
                         (struct sockaddr *)&client, &len);

        if (n <= 0)
            continue;

        buffer[n] = '\0';

        float a, b, result;
        char op;

        // Read numbers and operator
        if (sscanf(buffer, "%f %c %f", &a, &op, &b) != 3)
        {
            strcpy(buffer, "Invalid request!");
        }
        else
        {
            switch (op)
            {
                case '+':
                    result = a + b;
                    break;

                case '-':
                    result = a - b;
                    break;

                case '*':
                    result = a * b;
                    break;

                case '/':
                    if (b == 0)
                    {
                        strcpy(buffer, "Division by zero!");
                        sendto(sockfd, buffer, strlen(buffer), 0,
                               (struct sockaddr *)&client, len);
                        continue;
                    }
                    result = a / b;
                    break;

                default:
                    strcpy(buffer, "Invalid operator!");
                    sendto(sockfd, buffer, strlen(buffer), 0,
                           (struct sockaddr *)&client, len);
                    continue;
            }

            // Prepare result
            snprintf(buffer, sizeof(buffer),
                     "Result = %.2f", result);
        }

        // Send result to client
        sendto(sockfd, buffer, strlen(buffer), 0,
               (struct sockaddr *)&client, len);
    }

    close(sockfd);
    return 0;
}

// client

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main()
{
    int sockfd;
    char buffer[100];
    struct sockaddr_in server;
    socklen_t len = sizeof(server);

    // Create UDP socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    if (sockfd < 0)
    {
        perror("Socket failed");
        return 1;
    }

    // Configure server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(1234);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    float a, b;
    char op;

    // Take input
    printf("Enter first number: ");
    scanf("%f", &a);

    printf("Enter operator (+, -, *, /): ");
    scanf(" %c", &op);

    printf("Enter second number: ");
    scanf("%f", &b);

    // Prepare calculation message
    snprintf(buffer, sizeof(buffer),
             "%.2f %c %.2f", a, op, b);

    // Send request to server
    sendto(sockfd, buffer, strlen(buffer), 0,
           (struct sockaddr *)&server, len);

    // Receive result
    int n = recvfrom(sockfd, buffer, sizeof(buffer) - 1, 0,
                     (struct sockaddr *)&server, &len);

    if (n > 0)
    {
        buffer[n] = '\0';
        printf("Server reply: %s\n", buffer);
    }
    else
    {
        printf("No response from server.\n");
    }

    close(sockfd);
    return 0;
}
