
#include <stdio.h>

int main()
{
    int choice, ip[4], cidr;
    int mask[4], network[4], broadcast[4];
    int i, block, temp;

    do
    {
        printf("\n--- SUBNETTING MENU ---");
        printf("\n1. Find Subnet Mask");
        printf("\n2. Find Network ID");
        printf("\n3. Find Subnet Details");
        printf("\n4. Exit");

        printf("\nEnter choice: ");
        scanf("%d", &choice);

        if (choice == 1)
        {
            printf("Enter CIDR (0-32): ");
            scanf("%d", &cidr);

            if (cidr < 0 || cidr > 32)
            {
                printf("Invalid CIDR!\n");
                continue;
            }

            temp = cidr;

            for (i = 0; i < 4; i++)
            {
                if (temp >= 8)
                {
                    mask[i] = 255;
                    temp -= 8;
                }
                else if (temp > 0)
                {
                    mask[i] = 256 - (1 << (8 - temp));
                    temp = 0;
                }
                else
                {
                    mask[i] = 0;
                }
            }

            printf("Subnet Mask: %d.%d.%d.%d\n",
                   mask[0], mask[1], mask[2], mask[3]);
        }

        else if (choice == 2 || choice == 3)
        {
            printf("Enter IP address: ");
            if (scanf("%d.%d.%d.%d",
                      &ip[0], &ip[1], &ip[2], &ip[3]) != 4)
            {
                printf("Invalid IP Address!\n");
                return 0;
            }

            int valid = 1;

            for (i = 0; i < 4; i++)
            {
                if (ip[i] < 0 || ip[i] > 255)
                    valid = 0;
            }

            if (!valid)
            {
                printf("Invalid IP Address!\n");
                continue;
            }

            printf("Enter CIDR (0-32): ");
            scanf("%d", &cidr);

            if (cidr < 0 || cidr > 32)
            {
                printf("Invalid CIDR!\n");
                continue;
            }

            temp = cidr;

            for (i = 0; i < 4; i++)
            {
                if (temp >= 8)
                {
                    mask[i] = 255;
                    temp -= 8;
                }
                else if (temp > 0)
                {
                    mask[i] = 256 - (1 << (8 - temp));
                    temp = 0;
                }
                else
                {
                    mask[i] = 0;
                }

                network[i] = ip[i] & mask[i];
                broadcast[i] = network[i] | (255 - mask[i]);
            }

            printf("Subnet Mask: %d.%d.%d.%d\n",
                   mask[0], mask[1], mask[2], mask[3]);

            printf("Network ID: %d.%d.%d.%d\n",
                   network[0], network[1],
                   network[2], network[3]);

            if (choice == 3)
            {
                printf("Broadcast Address: %d.%d.%d.%d\n",
                       broadcast[0], broadcast[1],
                       broadcast[2], broadcast[3]);

                block = 1;

                for (i = 0; i < 4; i++)
                {
                    if (mask[i] != 255)
                    {
                        block = 256 - mask[i];
                        break;
                    }
                }

                printf("Block Size: %d\n", block);

                printf("Subnet Ranges:\n");

                for (int start = 0; start < 256; start += block)
                {
                    printf("%d - %d\n",
                           start, start + block - 1);
                }
            }
        }

        else if (choice != 4)
        {
            printf("Invalid Choice!\n");
        }

    } while (choice != 4);

    printf("Program Ended.\n");

    return 0;
}
