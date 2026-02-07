#include <stdio.h>
#include <stdlib.h>
#include <time.h>
int main() {
  srand(time(0));
  int number, guess, tries = 1, i1 = 1, i2 = 50;
  guess = (rand() % i2) + i1;
  printf("Enter a number (1-50), and the AI will try to guess it in 5 tries: ");
  scanf(" %d", &number);
  while (tries < 5) {
    if (guess == number) {
      printf("The AI guessed your number in %d tries.\n", tries);
      return 0;
    } else if (guess > number) {
      printf("The AI guessed higher.\n");
      i2 = guess;
      guess = (rand() % i2) + i1;
      tries++;
    } else if (guess < number) {
      printf("The AI guessed higher.\n");
      i1 = guess;
      guess = (rand() % i2) + i1;
      tries++;
    }
  }
  printf("The AI did not guess your number.\n");
  return 0;
}
