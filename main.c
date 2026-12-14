#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

#define MAX_PRODUCTS 100

struct Product {
    int code;
    char name[50];
    char category[20];
    float price;
    int stock;
};

void addProduct(struct Product inv[], int *counter);
void viewProduct(struct Product inv[], int counter);
float processSale(struct Product inv[], int count);
float calculateInventoryValue(struct Product inv[], int count);
void displayLowStockAlerts(struct Product inv[], int count);
int findMostExpensiveIndex(struct Product inv[], int count);
void searchByCode(struct Product inv[], int count);
void sortProductsByPrice(struct Product inv[], int count);
void displayStoreAnalytics(struct Product inv[], int count, float dailyRevenue);

void addProduct(struct Product inv[], int *counter) {
    if (*counter >= MAX_PRODUCTS) {
        printf("\nInventory is full.\n");
        return;
    }

    printf("Enter Code: ");scanf("%d", &inv[*counter].code);
    printf("Enter Name: ");scanf("%49s", inv[*counter].name);
    printf("Enter Category: ");scanf("%19s", inv[*counter].category);
    printf("Enter Price: ");scanf("%f", &inv[*counter].price);
    printf("Enter Stock: ");scanf("%d", &inv[*counter].stock);

    (*counter)++;
    printf("\nProduct added successfully.\n");
}

void viewProduct(struct Product inv[], int counter) {
    printf("\n==== PRODUCT LIST ====\n");
    if (counter == 0) {
        printf("Inventory is empty.\n");
        return;
    }
    for (int i = 0; i < counter; i++) {
        printf("Code:     %d\n", inv[i].code);
        printf("Name:     %s\n", inv[i].name);
        printf("Category: %s\n", inv[i].category);
        printf("Price:    $%.2f\n", inv[i].price);
        printf("Stock:    %d\n\n", inv[i].stock);
    }
}

float processSale(struct Product inv[], int count) {
    int code, qty;
    float subtotal = 0.0f;

    while (true) {
        printf("\nEnter product code (0 to finish): ");
        if (scanf("%d", &code) != 1) {
            while (getchar() != '\n');
            printf("Invalid input. Please enter a number.\n");
            continue;
        }

        if (code == 0) {
            break;
        }

        bool found = false;
        for (int i = 0; i < count; i++) {
            if (code == inv[i].code) {
                found = true;
                printf("Product found (Available stock: %d, Price: $%.2f)\n",
                       inv[i].stock, inv[i].price);
                printf("Enter quantity: ");
                scanf("%d", &qty);

                if (qty > 0 && qty <= inv[i].stock) {
                    inv[i].stock -= qty;
                    subtotal += qty * inv[i].price;
                    printf("Added %d unit(s) of Product %d to cart.\n", qty, code);
                } else if (qty <= 0) {
                    printf("Error: Quantity must be greater than 0.\n");
                } else {
                    printf("Error: Insufficient stock. Only %d available.\n", inv[i].stock);
                }
                break;
            }
        }
        if (!found) {
            printf("Product code %d not found.\n", code);
        }
    }

    float discountRate = 0.0f;
    if (subtotal >= 100.0f) {
        discountRate = 0.15f;
    } else if (subtotal >= 50.0f) {
        discountRate = 0.10f;
    } else if (subtotal >= 20.0f) {
        discountRate = 0.05f;
    }

    float discountAmount = subtotal * discountRate;
    float finalTotal = subtotal - discountAmount;

    printf("\n==============================\n");
    printf("       CUSTOMER RECEIPT       \n");
    printf("==============================\n");
    printf("Subtotal:        $%8.2f\n", subtotal);
    printf("Discount (%.0f%%):  -$%8.2f\n", discountRate * 100, discountAmount);
    printf("------------------------------\n");
    printf("Final Total:     $%8.2f\n", finalTotal);
    printf("==============================\n\n");

    return finalTotal;
}

float calculateInventoryValue(struct Product inv[], int count) {
    float invValue = 0.0f;
    for (int i = 0; i < count; i++) {
        invValue += inv[i].price * inv[i].stock;
    }
    return invValue;
}

void displayLowStockAlerts(struct Product inv[], int count) {
    int found = 0;
    printf("\n--- Low-Stock Alerts (Stock < 5) ---\n");
    for (int i = 0; i < count; i++) {
        if (inv[i].stock < 5) {
            printf("Code: %d | %-20s | Stock: %d\n",
                   inv[i].code, inv[i].name, inv[i].stock);
            found = 1;
        }
    }
    if (!found) {
        printf("All items are sufficiently stocked.\n");
    }
}

int findMostExpensiveIndex(struct Product inv[], int count) {
    if (count <= 0) {
        return -1;
    }

    int maxIndex = 0;
    for (int i = 1; i < count; i++) {
        if (inv[i].price > inv[maxIndex].price) {
            maxIndex = i;
        }
    }
    return maxIndex;
}

void displayStoreAnalytics(struct Product inv[], int count, float dailyRevenue) {
    printf("\n========== STORE ANALYTICS ==========\n");

    float totalValue = calculateInventoryValue(inv, count);
    printf("Total Inventory Value : $%.2f\n", totalValue);
    printf("Total Daily Revenue   : $%.2f\n", dailyRevenue);

    int maxIdx = findMostExpensiveIndex(inv, count);
    if (maxIdx != -1) {
        printf("Most Expensive Item   : %s ($%.2f)\n",
               inv[maxIdx].name, inv[maxIdx].price);
    } else {
        printf("Most Expensive Item   : N/A (Inventory empty)\n");
    }

    displayLowStockAlerts(inv, count);
    printf("=====================================\n");
}

void searchByCode(struct Product inv[], int count) {
    int targetCode;
    int found = 0;

    printf("Enter product code: ");
    scanf("%d", &targetCode);

    for (int i = 0; i < count; i++) {
        if (targetCode == inv[i].code) {
            printf("\nProduct Found!\n");
            printf("Code     : %d\n", inv[i].code);
            printf("Name     : %s\n", inv[i].name);
            printf("Category : %s\n", inv[i].category);
            printf("Price    : $%.2f\n", inv[i].price);
            printf("Stock    : %d\n", inv[i].stock);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Product not found.\n");
    }
}

void sortProductsByPrice(struct Product inv[], int count) {
    if (count <= 1) {
        printf("\nNot enough products to sort.\n");
        return;
    }

    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (inv[j].price > inv[j + 1].price) {
                struct Product temp = inv[j];
                inv[j] = inv[j + 1];
                inv[j + 1] = temp;
            }
        }
    }
    printf("\nProducts sorted by price (low to high).\n");
    viewProduct(inv, count);
}

int main() {
    struct Product inv[MAX_PRODUCTS];
    int choice;
    int counter = 0;
    float dailyRevenue = 0.0f;

    do {
        printf("\n=== MINI-MART INVENTORY & POS ===\n");
        printf("1. Add Product\n2. View Inventory\n3. Process Sale\n");
        printf("4. Store Analytics\n5. Search Product\n6. Sort by Price\n0. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addProduct(inv, &counter);
                break;
            case 2:
                viewProduct(inv, counter);
                break;
            case 3:
                dailyRevenue += processSale(inv, counter);
                break;
            case 4:
                displayStoreAnalytics(inv, counter, dailyRevenue);
                break;
            case 5:
                searchByCode(inv, counter);
                break;
            case 6:
                sortProductsByPrice(inv, counter);
                break;
            case 0:
                printf("Thanks for using our service (-_-)\n");
                break;
            default:
                printf("Invalid input.\n");
                break;
        }
    } while (choice != 0);

    return 0;
}