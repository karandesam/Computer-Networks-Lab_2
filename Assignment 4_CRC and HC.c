
/// CRC 
#include <stdio.h>
#include <string.h>

int main()
{
    char msg[100], key[50], temp[150];
    char quotient[100];

    int m, k, i, j;

    printf("Enter message in binary: ");
    scanf("%99s", msg);

    printf("Enter generator key in binary: ");
    scanf("%49s", key);

    m = strlen(msg);
    k = strlen(key);

    // Append k-1 zeros to message
    strcpy(temp, msg);

    for (i = 0; i < k - 1; i++)
        temp[m + i] = '0';

    temp[m + k - 1] = '\0';

    printf("\nMessage after appending zeros: %s\n", temp);

    // Initialize quotient
    for (i = 0; i < m; i++)
        quotient[i] = '0';

    quotient[m] = '\0';

    // Modulo-2 division using XOR
    for (i = 0; i < m; i++)
    {
        if (temp[i] == '1')
        {
            quotient[i] = '1';

            for (j = 0; j < k; j++)
            {
                if (temp[i + j] == key[j])
                    temp[i + j] = '0';
                else
                    temp[i + j] = '1';
            }
        }
    }

    printf("Quotient: %s\n", quotient);

    // Display remainder
    printf("Remainder: ");

    for (i = m; i < m + k - 1; i++)
        printf("%c", temp[i]);

    printf("\n");

    // Display final CRC codeword
    printf("Final CRC: %s", msg);

    for (i = m; i < m + k - 1; i++)
        printf("%c", temp[i]);

    printf("\n");

    return 0;
}

/// HC 


#include <stdio.h>
#include <string.h>

int main()
{
    char data[20], originalData[8];
    int h[12] = {0};
    int errorPosition, R1, R2, R4, R8, error;
    int i;

    printf("Enter 7-bit data: ");
    scanf("%19s", data);

    if (strlen(data) != 7)
    {
        printf("Enter exactly 7 bits!\n");
        return 0;
    }

    for (i = 0; i < 7; i++)
    {
        if (data[i] != '0' && data[i] != '1')
        {
            printf("Invalid binary input!\n");
            return 0;
        }
    }

    // Place data bits in Hamming code positions
    h[11] = data[0] - '0';
    h[10] = data[1] - '0';
    h[9]  = data[2] - '0';
    h[7]  = data[3] - '0';
    h[6]  = data[4] - '0';
    h[5]  = data[5] - '0';
    h[3]  = data[6] - '0';

    // Calculate parity bits (Even Parity)
    h[1] = h[3] ^ h[5] ^ h[7] ^ h[9] ^ h[11];
    h[2] = h[3] ^ h[6] ^ h[7] ^ h[10] ^ h[11];
    h[4] = h[5] ^ h[6] ^ h[7];
    h[8] = h[9] ^ h[10] ^ h[11];

    printf("\nParity Bits:\n");
    printf("R1 = %d\n", h[1]);
    printf("R2 = %d\n", h[2]);
    printf("R4 = %d\n", h[4]);
    printf("R8 = %d\n", h[8]);

    printf("\nTransmitted Hamming Code: ");
    for (i = 11; i >= 1; i--)
        printf("%d", h[i]);
    printf("\n");

    printf("\nEnter error position (1-11, 0 for no error): ");

    if (scanf("%d", &errorPosition) != 1)
    {
        printf("Invalid input!\n");
        return 0;
    }

    if (errorPosition < 0 || errorPosition > 11)
    {
        printf("Invalid error position!\n");
        return 0;
    }

    // Introduce an error
    if (errorPosition >= 1)
        h[errorPosition] ^= 1;

    printf("\nReceived Code: ");
    for (i = 11; i >= 1; i--)
        printf("%d", h[i]);
    printf("\n");

    // Receiver parity checking
    R1 = h[1] ^ h[3] ^ h[5] ^ h[7] ^ h[9] ^ h[11];
    R2 = h[2] ^ h[3] ^ h[6] ^ h[7] ^ h[10] ^ h[11];
    R4 = h[4] ^ h[5] ^ h[6] ^ h[7];
    R8 = h[8] ^ h[9] ^ h[10] ^ h[11];

    printf("\nReceiver Parity Check:\n");
    printf("R1 = %d\n", R1);
    printf("R2 = %d\n", R2);
    printf("R4 = %d\n", R4);
    printf("R8 = %d\n", R8);

    // Calculate error position (Syndrome)
    error = R1 + R2 * 2 + R4 * 4 + R8 * 8;

    if (error == 0)
    {
        printf("\nNo Error Detected!\n");
    }
    else if (error <= 11)
    {
        printf("\nError detected at position: %d\n", error);
        h[error] ^= 1;
        printf("Error corrected.\n");
    }
    else
    {
        printf("\nInvalid syndrome; error cannot be corrected.\n");
        return 0;
    }

    printf("Corrected Hamming Code: ");
    for (i = 11; i >= 1; i--)
        printf("%d", h[i]);
    printf("\n");

    // Extract original 7-bit data
    originalData[0] = h[11] + '0';
    originalData[1] = h[10] + '0';
    originalData[2] = h[9] + '0';
    originalData[3] = h[7] + '0';
    originalData[4] = h[6] + '0';
    originalData[5] = h[5] + '0';
    originalData[6] = h[3] + '0';
    originalData[7] = '\0';

    printf("Corrected Message: %s\n", originalData);

    return 0;
}
