/// sewrver 

#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main()
{
    int server_fd, client_fd;
    struct sockaddr_in server, client;
    char buffer[100];
    float a, b, result;
    char op;
    socklen_t len = sizeof(client);

    // Create socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (server_fd < 0)
    {
        perror("Socket failed");
        return 1;
    }

    // Configure server
    memset(&server, 0, sizeof(server));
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

    printf("Calculator server waiting for client...\n");

    // Accept client
    client_fd = accept(server_fd,
                       (struct sockaddr *)&client, &len);

    if (client_fd < 0)
    {
        perror("Accept failed");
        close(server_fd);
        return 1;
    }

    // Receive calculation
    memset(buffer, 0, sizeof(buffer));

    if (read(client_fd, buffer, sizeof(buffer) - 1) <= 0)
    {
        printf("Failed to receive calculation.\n");
        close(client_fd);
        close(server_fd);
        return 1;
    }

    if (sscanf(buffer, "%f %c %f", &a, &op, &b) != 3)
    {
        strcpy(buffer, "Error: Invalid input");
        write(client_fd, buffer, strlen(buffer));
        close(client_fd);
        close(server_fd);
        return 0;
    }

    // Perform calculation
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
                strcpy(buffer, "Error: Division by zero");
                write(client_fd, buffer, strlen(buffer));
                close(client_fd);
                close(server_fd);
                return 0;
            }
            result = a / b;
            break;

        default:
            strcpy(buffer, "Error: Invalid operator");
            write(client_fd, buffer, strlen(buffer));
            close(client_fd);
            close(server_fd);
            return 0;
    }

    // Send result to client
    snprintf(buffer, sizeof(buffer), "Result = %.2f", result);

    write(client_fd, buffer, strlen(buffer));

    printf("Calculation: %.2f %c %.2f = %.2f\n",
           a, op, b, result);

    close(client_fd);
    close(server_fd);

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
    struct sockaddr_in server;
    char buffer[100];
    float a, b;
    char op;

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

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server,
                sizeof(server)) < 0)
    {
        perror("Connection failed");
        close(sockfd);
        return 1;
    }

    // Accept input
    printf("Enter first number: ");
    scanf("%f", &a);

    printf("Enter operator (+, -, *, /): ");
    scanf(" %c", &op);

    printf("Enter second number: ");
    scanf("%f", &b);

    // Send calculation
    snprintf(buffer, sizeof(buffer), "%.2f %c %.2f", a, op, b);

    write(sockfd, buffer, strlen(buffer));

    // Receive result
    memset(buffer, 0, sizeof(buffer));

    read(sockfd, buffer, sizeof(buffer) - 1);

    printf("Server response: %s\n", buffer);

    close(sockfd);

    return 0;
}
