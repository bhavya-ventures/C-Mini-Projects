#include <stdio.h>
#include <stdlib.h>
#include <time.h>
int main(){
    srand(time(0));
    int secret = rand() % 100 + 1;
    int guess;
    int attempts = 0;

    printf("===NUMBER GUESSING GAME===\n");
    printf("I have picked a number between 1 and 100.\n");
    do{
        printf("Enter your guess: ");
        scanf("%d", &guess);
        attempts++;

        if(guess>secret){
            printf("Too High! Try again.\n");
         } else if (guess<secret){
            printf("Too low! Try again.\n");
         } else {
            printf("Correct! You guess it in %d attempts.\n",attempts);
         }
    } while (guess != secret);


    return 0;
}