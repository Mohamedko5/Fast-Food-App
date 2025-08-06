#include <stdio.h>

#define TAX_RATE 0.06   // 6% tax
#define DISCOUNT_RATE 0.1 // 10% discount for orders above $50

// Menu items
const char *menu[] = {"Burger", "Pizza", "Fries", "Soda", "Ice Cream"};
const float prices[] = {5.99, 7.99, 2.99, 1.99, 3.49};
const int menuSize = 5;

void displayMenu() {
    printf("--- Menu ---\n");
    for (int i = 0; i < menuSize; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i], prices[i]);
    }
    printf("0. Finish Order\n");
    printf("%d. View Current Order\n", menuSize + 1); // Option to view current order
}

void viewCurrentOrder(const int quantities[], const float prices[], const char *menu[], int menuSize) {
    printf("\n--- Current Order ---\n");
    int isEmpty = 1; // Flag to check if the order is empty
    for (int i = 0; i < menuSize; i++) {
        if (quantities[i] > 0) {
            printf("%s x %d = $%.2f\n", menu[i], quantities[i], quantities[i] * prices[i]);
            isEmpty = 0;
        }
    }
    if (isEmpty) {
        printf("Your order is currently empty.\n");
    }
    printf("---------------------\n");
}

int main() {
    int quantities[menuSize];
    for (int i = 0; i < menuSize; i++) {
        quantities[i] = 0; 
    }
    int choice;
    float total = 0.0;

    printf("Welcome to Omdurman Fast Food Corner!\n\n");

    do {
        displayMenu();
        printf("\nSelect an item to order (1-%d), view current order (%d), or 0 to finish: ", menuSize, menuSize + 1);
        scanf("%d", &choice);

        if (choice == 0) {
            break;
        } else if (choice == menuSize + 1) {
            viewCurrentOrder(quantities, prices, menu, menuSize); // View current order
        } else if (choice < 0 || choice > menuSize + 1) {
            printf("Invalid choice. Please try again.\n");
        } else {
            printf("Enter quantity for %s (negative value to cancel): ", menu[choice - 1]);
            int quantity;
            scanf("%d", &quantity);

            if (quantity > 0) {
                quantities[choice - 1] += quantity; // Add quantity
                printf("%d %s(s) added to your order.\n", quantity, menu[choice - 1]);
            } else if (quantity < 0) {
                int cancelQuantity = -quantity; // Convert to positive
                if (quantities[choice - 1] >= cancelQuantity) {
                    quantities[choice - 1] -= cancelQuantity; // Reduce quantity
                    printf("%d %s(s) canceled from your order.\n", cancelQuantity, menu[choice - 1]);
                } else {
                    printf("Cannot cancel more than the current quantity. Skipping.\n");
                }
            } else {
                printf("Invalid quantity. Skipping.\n");
            }
        }
    } while (choice != 0);

    // Calculate total and apply discounts and tax
    for (int i = 0; i < menuSize; i++) {
        total += quantities[i] * prices[i];
    }

    float discount = (total > 50) ? total * DISCOUNT_RATE : 0.0;
    float tax = (total - discount) * TAX_RATE;
    float finalTotal = total - discount + tax;

    // Display the order summary
    printf("\n--- Order Summary ---\n");
    for (int i = 0; i < menuSize; i++) {
        if (quantities[i] > 0) {
            printf("%s x %d = $%.2f\n", menu[i], quantities[i], quantities[i] * prices[i]);
        }
    }
    printf("Subtotal: $%.2f\n", total);
    printf("Discount: -$%.2f\n", discount);
    printf("Tax: +$%.2f\n", tax);
    printf("Total: $%.2f\n", finalTotal);

    printf("\nThank you for ordering with us!\n");

    return 0;
}

