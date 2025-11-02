#include <stdio.h>
#include <string.h>

void inputCustomer(char custName[], char custCNIC[]);
void setupStock(int prodCode[], int prodQty[], float prodPrice[]);
void showStock(int prodCode[], int prodQty[], float prodPrice[]);
void addToCartSystem(int prodCode[], int prodQty[], float prodPrice[], float *grandTotal);
void printReceipt(float *grandTotal, char custName[], char custCNIC[]);

int main() {
    int prodCode[4], prodQty[4];
    float prodPrice[4], grandTotal = 0;
    char custName[50], custCNIC[20];
    int menuChoice, customerAdded = 0;

    setupStock(prodCode, prodQty, prodPrice);

    while (1) {
        printf("\n========= SUPERMARKET MENU =========\n");
        printf("1. Enter Customer Information\n");
        printf("2. Display Available Stock\n");
        printf("3. Add Item to Shopping Cart\n");
        printf("4. Print Customer Receipt\n");
        printf("5. Exit Program\n");
        printf("====================================\n");
        printf("Enter your choice: ");
        scanf("%d", &menuChoice);

        switch (menuChoice) {
            case 1:
                inputCustomer(custName, custCNIC);
                customerAdded = 1;
                break;
            case 2:
                showStock(prodCode, prodQty, prodPrice);
                break;
            case 3:
                if (!customerAdded) {
                    printf("\nPlease enter customer details first!\n");
                } else {
                    addToCartSystem(prodCode, prodQty, prodPrice, &grandTotal);
                }
                break;
            case 4:
                if (!customerAdded) {
                    printf("\nPlease enter customer details first!\n");
                } else {
                    printReceipt(&grandTotal, custName, custCNIC);
                }
                break;
            case 5:
                printf("\nExiting system. Thank you for visiting!\n");
                return 0;
            default:
                printf("\nInvalid choice! Please try again.\n");
        }
    }
}

void inputCustomer(char custName[], char custCNIC[]) {
    printf("\n========= CUSTOMER DETAILS =========\n");
    printf("Enter customer name: ");
    scanf(" %[^\n]", custName);
    printf("Enter CNIC number: ");
    scanf("%s", custCNIC);
    printf("Customer added successfully!\n");
}

void setupStock(int prodCode[], int prodQty[], float prodPrice[]) {
    prodCode[0] = 001; prodQty[0] = 50; prodPrice[0] = 100.0;
    prodCode[1] = 002; prodQty[1] = 10; prodPrice[1] = 200.0;
    prodCode[2] = 003; prodQty[2] = 20; prodPrice[2] = 300.0;
    prodCode[3] = 004; prodQty[3] = 8;  prodPrice[3] = 150.0;
}

void showStock(int prodCode[], int prodQty[], float prodPrice[]) {
    int i;
    printf("\n========= INVENTORY STATUS =========\n");
    printf("Product Code\tQuantity\tPrice per Unit\n");
    printf("-------------------------------------------\n");
    for (i = 0; i < 4; i++) {
        printf("%03d\t\t%d\t\t%.2f\n", prodCode[i], prodQty[i], prodPrice[i]);
    }
}

void addToCartSystem(int prodCode[], int prodQty[], float prodPrice[], float *grandTotal) {
    int selectedCode, buyQty, i, found = 0;
    printf("\n========= ADD TO CART =========\n");
    printf("Enter Product Code: ");
    scanf("%d", &selectedCode);

    for (i = 0; i < 4; i++) {
        if (prodCode[i] == selectedCode) {
            found = 1;
            printf("Enter Quantity: ");
            scanf("%d", &buyQty);

            if (prodQty[i] >= buyQty) {
                prodQty[i] -= buyQty;
                float itemCost = prodPrice[i] * buyQty;
                *grandTotal += itemCost;
                printf("Added to cart! Item total: %.2f\n", itemCost);
                printf("Remaining stock: %d units.\n", prodQty[i]);
            } else {
                printf("Insufficient stock! Only %d items available.\n", prodQty[i]);
            }
            break;
        }
    }

    if (!found) {
        printf("Invalid product code! Please try again.\n");
    }
}

void printReceipt(float *grandTotal, char custName[], char custCNIC[]) {
    if (*grandTotal == 0) {
        printf("\nYour cart is empty! Please add items first.\n");
        return;
    }

    float discount = 0, finalAmount = *grandTotal;
    char voucher[30], opt;

    printf("\nDo you have a promo code? (y/n): ");
    scanf(" %c", &opt);

    if (opt == 'y' || opt == 'Y') {
        printf("Enter promo code: ");
        scanf("%s", voucher);

        if (strcmp(voucher, "Eid2025") == 0) {
            discount = *grandTotal * 0.25;
            finalAmount = *grandTotal - discount;
            printf("Promo code accepted! You saved %.2f\n", discount);
        } else {
            printf("Invalid promo code entered.\n");
        }
    }

    printf("\n========= PURCHASE RECEIPT =========\n");
    printf("Customer Name : %s\n", custName);
    printf("CNIC Number   : %s\n", custCNIC);
    printf("------------------------------------\n");
    printf("Total Amount  : %.2f\n", *grandTotal);
    printf("Discount      : %.2f\n", discount);
    printf("Final Payable : %.2f\n", finalAmount);
    printf("====================================\n");

    *grandTotal = 0;
}
