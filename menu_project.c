#include <stdio.h>
#include <string.h>

/* Global variables */
char menuItems[20][30] = {
    "Burger", "Pizza", "Pasta", "Coffee"
};
float prices[20] = {5.0, 8.0, 6.5, 2.5};

int itemCount = 4;
int adminPassword = 1234;

/* Function declarations */
void showMenu();
void takeOrder();
void adminMenu();
void clearScreen();

/* MAIN FUNCTION */
int main() {
    int choice;
    char confirm;

    do {
        clearScreen();

        printf("===== RESTAURANT MENU SYSTEM =====\n");
        printf("1. Show Menu & Order\n");
        printf("2. Admin Menu\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            takeOrder();
        }
        else if (choice == 2) {
            adminMenu();
        }
        else if (choice == 3) {
            printf("Are you sure you want to exit? (y/n): ");
            scanf(" %c", &confirm);

            if (confirm == 'y' || confirm == 'Y') {
                printf("Thank you for visiting!\n");
                break;
            }
        }
        else {
            printf("Invalid choice!\n");
        }

    } while (1);

    return 0;
}

/* CLEAR SCREEN FUNCTION */
void clearScreen() {
    int i;
    for (i = 0; i < 30; i++) {
        printf("\n");
    }
}

/* SHOW MENU FUNCTION */
void showMenu() {
    int i;
    printf("\n----- MENU -----\n");
    for (i = 0; i < itemCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menuItems[i], prices[i]);
    }
    printf("0. Back to Main Menu\n");
}

/* TAKE ORDER FUNCTION (DISCOUNT ONLY) */
void takeOrder() {
    int choice, qty;
    float total = 0, discount = 0, finalAmount;
    char more;

    do {
        showMenu();

        printf("Enter item number: ");
        scanf("%d", &choice);

        if (choice == 0) {
            return;
        }

        if (choice < 1 || choice > itemCount) {
            printf("Invalid item!\n");
            continue;
        }

        printf("Enter quantity: ");
        scanf("%d", &qty);

        float cost = prices[choice - 1] * qty;
        total = total + cost;

        printf("%s x %d = $%.2f\n",
               menuItems[choice - 1], qty, cost);

        printf("Order more? (y/n): ");
        scanf(" %c", &more);

    } while (more == 'y' || more == 'Y');

    /* DISCOUNT CALCULATION */
    if (total > 25) {
        discount = total * 0.10;
    }

    finalAmount = total - discount;

    printf("\n----- BILL -----\n");
    printf("Subtotal : $%.2f\n", total);
    printf("Discount : $%.2f\n", discount);
    printf("Final Bill: $%.2f\n", finalAmount);
}

/* ADMIN MENU FUNCTION */
void adminMenu() {
    int pass, choice;

    printf("\nEnter admin password: ");
    scanf("%d", &pass);

    if (pass != adminPassword) {
        printf("Wrong password!\n");
        return;
    }

    do {
        printf("\n----- ADMIN MENU -----\n");
        printf("1. Add Item\n");
        printf("2. Remove Item\n");
        printf("3. Back\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            if (itemCount < 20) {
                printf("Enter item name: ");
                scanf("%s", menuItems[itemCount]);

                printf("Enter price: ");
                scanf("%f", &prices[itemCount]);

                itemCount++;
                printf("Item added successfully.\n");
            } else {
                printf("Menu is full!\n");
            }
        }
        else if (choice == 2) {
            int index, i;
            showMenu();

            printf("Enter item number to remove: ");
            scanf("%d", &index);

            if (index < 1 || index > itemCount) {
                printf("Invalid item!\n");
            } else {
                for (i = index - 1; i < itemCount - 1; i++) {
                    strcpy(menuItems[i], menuItems[i + 1]);
                    prices[i] = prices[i + 1];
                }
                itemCount--;
                printf("Item removed successfully.\n");
            }
        }

    } while (choice != 3);
}