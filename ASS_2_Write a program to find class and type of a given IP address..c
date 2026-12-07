
#include <stdio.h>

int main()
{
    int a, b, c, d;

    printf("Enter IP address: ");
    scanf("%d.%d.%d.%d", &a, &b, &c, &d);

    // Check IP address validity
    if (a < 0 || a > 255 ||
        b < 0 || b > 255 ||
        c < 0 || c > 255 ||
        d < 0 || d > 255)
    {
        printf("Invalid IP Address\n");
        return 0;
    }

    printf("Valid IP Address\n");

    // Find IP address class
    if (a >= 1 && a <= 126)
        printf("Class: A\n");

    else if (a == 127)
        printf("Type: Loopback Address\n");

    else if (a >= 128 && a <= 191)
        printf("Class: B\n");

    else if (a >= 192 && a <= 223)
        printf("Class: C\n");

    else if (a >= 224 && a <= 239)
        printf("Class: D (Multicast)\n");

    else if (a >= 240 && a <= 255)
        printf("Class: E (Experimental)\n");

    else
    {
        printf("Invalid IP Class\n");
        return 0;
    }

    // Find Private or Public IP
    if (a == 10 ||
        (a == 172 && b >= 16 && b <= 31) ||
        (a == 192 && b == 168))
    {
        printf("IP Type: Private\n");
    }
    else if (a >= 1 && a <= 223 && a != 127)
    {
        printf("IP Type: Public\n");
    }
    else
    {
        printf("IP Type: Reserved or Special\n");
    }

    return 0;
}
