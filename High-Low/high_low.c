#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define COST 10
int main() {
  int credits = 0, number, guess;
  time_t t;
  char choice = 'N';
  srand(time(&t));
  printf("Welcome to the number guesser!\nA guess at the number is 10 "
         "credits.\nPlease enter how much credits do you have "
         "(max: 100, min: "
         "10): ");
  scanf(" %d", &credits);
  printf("\nGenerating a number...\n");
  number = (rand() % 100) + 1;
  do {
    printf("Please guess a number (1-100): ");
    scanf(" %d", &guess);
    credits -= COST;
    if (guess == number) {
      printf("You guessed the number, and you have %d credits left\n", credits);
      return 0;
    } else {
      if (guess > number) {
        printf("Guess lower!\n");

      } else if (guess < number) {
        printf("Guess higher!\n");
      }
    }
    if (credits >= COST) {
      printf("You have %d credits left, do you wish to keep playing?\n",
             credits);
      scanf(" %c", &choice);
    }
  } while (credits >= COST && toupper(choice) == 'Y');
  if (credits < COST) {
    printf("I am sorry you are out of credits!\n");
  } else if (toupper(choice) == 'N') {
    printf("You chose to not play anymore, %d credits left", credits);
  }
  return 0;
}
