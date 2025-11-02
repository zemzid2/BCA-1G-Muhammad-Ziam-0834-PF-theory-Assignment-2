#include <stdio.h>
#include <string.h>

void addBook(int isbns[], char titles[][50], float prices[], int quantities[], int *bookCount);
void makeSale(int isbns[], char titles[][50], float prices[], int quantities[], int bookCount);
void lowStockReport(int isbns[], char titles[][50], float prices[], int quantities[], int bookCount);

int main() {
    int isbns[100];
    char titles[100][50];
    float prices[100];
    int quantities[100];
    int totalBooks = 0;
    int option;

    while (1) {
        printf("\n========== BOOK INVENTORY ==========\n");
        printf("1. Add Book\n");
        printf("2. Record Sale\n");
        printf("3. Low Stock Report\n");
        printf("4. Exit\n");
        printf("Select option: ");
        scanf("%d", &option);

        switch (option) {
            case 1:
                addBook(isbns, titles, prices, quantities, &totalBooks);
                break;
            case 2:
                makeSale(isbns, titles, prices, quantities, totalBooks);
                break;
            case 3:
                lowStockReport(isbns, titles, prices, quantities, totalBooks);
                break;
            case 4:
                printf("Closing program...\n");
                return 0;
            default:
                printf("Invalid option. Try again.\n");
        }
    }

    return 0;
}

void addBook(int isbns[], char titles[][50], float prices[], int quantities[], int *bookCount) {
    int newIsbn, qty;
    float cost;
    char name[50];

    printf("\n--- Add New Book ---\n");

    if (*bookCount >= 100) {
        printf("Inventory full! Cannot store more books.\n");
        return;
    }

    printf("Enter ISBN: ");
    scanf("%d", &newIsbn);

    for (int i = 0; i < *bookCount; i++) {
        if (isbns[i] == newIsbn) {
            printf("Duplicate ISBN not allowed!\n");
            return;
        }
    }

    isbns[*bookCount] = newIsbn;

    printf("Enter Title: ");
    getchar();
    fgets(name, 50, stdin);
    name[strcspn(name, "\n")] = 0;
    strcpy(titles[*bookCount], name);

    printf("Enter Price: ");
    scanf("%f", &cost);
    prices[*bookCount] = cost;

    printf("Enter Quantity: ");
    scanf("%d", &qty);
    quantities[*bookCount] = qty;

    (*bookCount)++;
    printf("Book added successfully.\n");
}

void makeSale(int isbns[], char titles[][50], float prices[], int quantities[], int bookCount) {
    int findIsbn, sold, found = 0;

    printf("\n--- Record Sale ---\n");
    printf("Enter ISBN: ");
    scanf("%d", &findIsbn);

    for (int i = 0; i < bookCount; i++) {
        if (isbns[i] == findIsbn) {
            found = 1;
            printf("Enter quantity sold: ");
            scanf("%d", &sold);

            if (quantities[i] >= sold) {
                quantities[i] -= sold;
                printf("Sale recorded. Remaining stock: %d\n", quantities[i]);
            } else {
                printf("Not enough stock! Only %d available.\n", quantities[i]);
            }
            break;
        }
    }

    if (!found) {
        printf("Book not found in records.\n");
    }
}

void lowStockReport(int isbns[], char titles[][50], float prices[], int quantities[], int bookCount) {
    printf("\n--- Low Stock Books ---\n");
    int anyLow = 0;

    for (int i = 0; i < bookCount; i++) {
        if (quantities[i] < 5) {
            printf("ISBN: %d | Title: %s | Price: %.2f | Qty: %d\n",
                   isbns[i], titles[i], prices[i], quantities[i]);
            anyLow = 1;
        }
    }

    if (!anyLow) {
        printf("No low-stock books currently.\n");
    }
}
