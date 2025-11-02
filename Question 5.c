#include <stdio.h>
#include <string.h>

void encodeMessage()
{
    char msg[500], rev[500], code[500];
    int len;

    printf("Enter message to encode: ");
    fgets(msg, sizeof(msg), stdin);
    msg[strcspn(msg, "\n")] = '\0';

    len = strlen(msg);

    for (int i = 0; i < len; i++)
    {
        rev[i] = msg[len - 1 - i];
    }
    rev[len] = '\0';

    for (int i = 0; i < len; i++)
    {
        code[i] = rev[i] ^ 18;
    }
    code[len] = '\0';

    printf("Encoded Message: %s\n", code);
}

void decodeMessage()
{
    char msg[500], temp[500], plain[500];
    int len;

    printf("Enter message to decode: ");
    fgets(msg, sizeof(msg), stdin);
    msg[strcspn(msg, "\n")] = '\0';

    len = strlen(msg);

    for (int i = 0; i < len; i++)
    {
        temp[i] = msg[i] ^ 18;
    }
    temp[len] = '\0';

    for (int i = 0; i < len; i++)
    {
        plain[i] = temp[len - 1 - i];
    }
    plain[len] = '\0';

    printf("Decoded Message: %s\n", plain);
}

int main()
{
    int choice;

    do
    {
        printf("\n=== TCS Secure Messenger ===\n");
        printf("1. Encode Message\n");
        printf("2. Decode Message\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        getchar();

        switch (choice)
        {
        case 1:
            encodeMessage();
            break;
        case 2:
            decodeMessage();
            break;
        case 3:
            printf("Exiting... Goodbye!\n");
            break;
        default:
            printf("Invalid option! Try again.\n");
        }

    } while (choice != 3);

    return 0;
}
