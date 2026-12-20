
#include <stdio.h>
#include "expense.h"

int main() {
    int choice;

    do {
        printf("\n================================\n");
        printf("       EXPENSE TRACKER\n");
        printf("================================\n");
        printf("1. Add Expense\n");
        printf("2. View All Expenses\n");
        printf("3. Search Expense\n");
        printf("4. Delete Expense\n");
        printf("5. Calculate Total Expenses\n");
        printf("6. Exit\n");
        printf("================================\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addExpense();
                break;

            case 2:
                viewExpenses();
                break;

            case 3:
                searchExpense();
                break;

            case 4:
                deleteExpense();
                break;

            case 5:
                calculateTotal();
                break;

            case 6:
                printf("\nThank you for using Expense Tracker!\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 6);

    return 0;
}
