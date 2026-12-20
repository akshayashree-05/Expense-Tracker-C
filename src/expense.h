#ifndef EXPENSE_H
#define EXPENSE_H

typedef struct {
    int id;
    char category[30];
    float amount;
    char date[15];
    char description[100];
} Expense;

void addExpense();
void viewExpenses();
void searchExpense();
void deleteExpense();
void calculateTotal();

#endif
