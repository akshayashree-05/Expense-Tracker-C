
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "expense.h"

#define FILE_NAME "expenses.txt"

void addExpense() {
    Expense e;
    FILE *fp = fopen(FILE_NAME, "a");

    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("\nEnter Expense ID: ");
    scanf("%d", &e.id);

    printf("Enter Category: ");
    scanf(" %29[^\n]", e.category);

    printf("Enter Amount: ");
    scanf("%f", &e.amount);

    printf("Enter Date (DD-MM-YYYY): ");
    scanf("%14s", e.date);

    printf("Enter Description: ");
    scanf(" %99[^\n]", e.description);

    fprintf(fp, "%d|%s|%.2f|%s|%s\n",
            e.id, e.category, e.amount,
            e.date, e.description);

    fclose(fp);

    printf("\nExpense added successfully!\n");
}

void viewExpenses() {
    Expense e;
    FILE *fp = fopen(FILE_NAME, "r");

    if (fp == NULL) {
        printf("\nNo expense records found!\n");
        return;
    }

    printf("\n--- All Expenses ---\n");

    while (fscanf(fp, "%d|%29[^|]|%f|%14[^|]|%99[^\n]\n",
                  &e.id, e.category, &e.amount,
                  e.date, e.description) == 5) {
        printf("\nID: %d\nCategory: %s\nAmount: %.2f\nDate: %s\nDescription: %s\n",
               e.id, e.category, e.amount,
               e.date, e.description);
    }

    fclose(fp);
}

void searchExpense() {
    Expense e;
    int id, found = 0;

    FILE *fp = fopen(FILE_NAME, "r");

    if (fp == NULL) {
        printf("\nNo expense records found!\n");
        return;
    }

    printf("Enter Expense ID to search: ");
    scanf("%d", &id);

    while (fscanf(fp, "%d|%29[^|]|%f|%14[^|]|%99[^\n]\n",
                  &e.id, e.category, &e.amount,
                  e.date, e.description) == 5) {
        if (e.id == id) {
            printf("\nExpense Found!\n");
            printf("Category: %s\nAmount: %.2f\nDate: %s\nDescription: %s\n",
                   e.category, e.amount, e.date, e.description);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("\nExpense not found!\n");

    fclose(fp);
}

void deleteExpense() {
    Expense e;
    int id, found = 0;

    FILE *fp = fopen(FILE_NAME, "r");
    FILE *temp = fopen("temp.txt", "w");

    if (fp == NULL || temp == NULL) {
        printf("\nUnable to open files!\n");
        if (fp != NULL) fclose(fp);
        if (temp != NULL) fclose(temp);
        return;
    }

    printf("Enter Expense ID to delete: ");
    scanf("%d", &id);

    while (fscanf(fp, "%d|%29[^|]|%f|%14[^|]|%99[^\n]\n",
                  &e.id, e.category, &e.amount,
                  e.date, e.description) == 5) {
        if (e.id == id) {
            found = 1;
        } else {
            fprintf(temp, "%d|%s|%.2f|%s|%s\n",
                    e.id, e.category, e.amount,
                    e.date, e.description);
        }
    }

    fclose(fp);
    fclose(temp);

    if (found) {
        if (remove(FILE_NAME) == 0 && rename("temp.txt", FILE_NAME) == 0)
            printf("\nExpense deleted successfully!\n");
        else
            printf("\nError updating expense file!\n");
    } else {
        remove("temp.txt");
        printf("\nExpense ID not found!\n");
    }
}

void calculateTotal() {
    Expense e;
    float total = 0;

    FILE *fp = fopen(FILE_NAME, "r");

    if (fp == NULL) {
        printf("\nNo expenses available!\n");
        return;
    }

    while (fscanf(fp, "%d|%29[^|]|%f|%14[^|]|%99[^\n]\n",
                  &e.id, e.category, &e.amount,
                  e.date, e.description) == 5) {
        total += e.amount;
    }

    fclose(fp);

    printf("\nTotal Expenses: Rs. %.2f\n", total);
}
