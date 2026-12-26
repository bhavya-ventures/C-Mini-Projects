#include <stdio.h>
#include <string.h>

struct Expense {
    char category[30];
    char item[50];
    float amount;
    };

void addExpense() {
    struct Expense e;
    FILE *fp;

    printf("Enter Category (food/travel/study): ");
    scanf("%s", e.category);
    printf("Enter item: ");
    scanf("%s", e.item);
    printf("Enter amount: ");
    scanf("%f", &e.amount);

    fp = fopen("expenses.txt", "a");
    fprintf(fp,"%s %s %.2f\n", e.category,e.item, e.amount);
    fclose(fp);

    printf("Expense saved!\n");
}  

void viewExpenses(){
    struct Expense e;
    float total = 0;
    FILE *fp = fopen("expenses.txt", "r");

    if (fp == NULL) {
        printf(" no Expenses found!\n");
        return;
    }

printf("\nCategory\tItem\tAmount\n");
while(fscanf(fp, "%s %s %f", e.category, e.item ,&e.amount) == 3)  {
    printf("%s\t%s\t%.2f\n", e.category, e.item, e.amount);
}  
fclose(fp);
}

void totalExpense() {
    struct Expense e;
    float total = 0;
    FILE *fp = fopen("expenses.txt","r");

    if (fp == NULL) {
        printf("no Expenses found!\n");
        return;
    }

    while(fscanf(fp, "%s %s %f", e.category, e.item, &e.amount)==3) {
        total += e.amount;
    }

    fclose(fp);
    printf("Total Expense: %.2f\n", total);
}

void categoryTotal() {
    struct Expense e;
    char search[30];
    float total=0;
    FILE *fp = fopen("expenses.txt", "r");

    if(fp == NULL) {
        printf("No expenses found!\n");
        return;
    }
    printf("Enter category to search: ");
    scanf("%s", search);
    while(fscanf(fp, "%s %s %f", e.category, e.item, &e.amount) == 3) {
        if(strcmp(e.category, search) == 0) {
            total += e.amount;
        }
    }
    fclose(fp);
    printf("Total spent on %s: %.2f\n", search, total);
}
int main() {
    int choice;

    while (1) {
        printf("\n---Personal Expense Tracker---\n");
        printf("1. Add Expense\n");
        printf("2. View All Expense\n");
        printf("3. Total Expense\n");
        printf("4. Category Wise Total\n");
        printf("5. Exit\n");
        printf("Enter Choice: ");
        scanf("%d", &choice);

    if( choice == 1) {
        addExpense();
    }    
    else if (choice == 2) {
        viewExpenses();
    }
    else if (choice == 3) {
        totalExpense();
    }
    else if (choice == 4) {
        categoryTotal();
    }
    else if(choice == 5){
        break;
    }
    else {
        printf("Invalid choice!\n");
    }
}
return 0;
}    
