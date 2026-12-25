#include<stdio.h>
struct Account {
    int accNO;
    char name[50];
    float balance;
};
int main () {
    struct Account acc;
    int choice;
    float amount;

printf("Enter Account Number:");
scanf("%d", &acc.accNO);
printf("Enter Your Name:");
scanf("%s", acc.name);
printf("Enter Initial Balance:");
scanf("%f", &acc.balance);

while(1){
    printf("\n---BANK MENU---\n");
    printf("1.Deposit\n2.Withdraw\n3.Check Balance\n4. Account Details\n5.Exit\n");
    printf("Enter Choice: ");
    scanf("%d", &choice);

    switch (choice){
        case 1:
              printf("Enter your amount to Deposit: ");
              scanf("%f", &amount);
              acc.balance +=amount;
              printf("Deposited! New Balance : %.2f\n", acc.balance);
              break;

        
        case 2:
              printf("Enter amount to withdraw: ");
              scanf("%f", &amount);
              if (amount> acc.balance)
                printf("Insufficient Balance!");
              else {
                acc.balance -= amount;
                printf("Withdraw! New Balance: %.2f\n",acc.balance);
            }
            break;

        case 3:
             printf("Current Balance: %.2f\n",acc.balance);
             break;   
        
        case 4:
             printf("\nAccount No: %d\nName: %s\nBalance: %.2f\n", acc.accNO, acc.name , acc.balance);
             break;    

        case 5:
             printf("Thank You\n") ;
             
         default:
             printf("Invalid choice!\n");
}              
}
return 0;
}