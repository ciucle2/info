#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
int main() {
  srand(time(0));
  int str = 0, mag = 0, hp = 0, total = 0;
  char choice;
  do {
    printf("Press r ro roll your stats: ");
    scanf(" %c", &choice);
    str = (rand() % 10) + 1;
    mag = (rand() % 10) + 1;
    hp = (rand() % 10) + 1;
    total = str + mag + hp;
    while (total < 10 || total > 20) {
      str = (rand() % 10) + 1;
      mag = (rand() % 10) + 1;
      hp = (rand() % 10) + 1;
      total = str + mag + hp;
    }
    printf("Strenght: %d\nMagic: %d\nHP: %d\n", str, mag, hp);
  } while (toupper(choice) == 'R');
  printf("Final stats\nStrenght: %d\nMagic: %d\nHP: %d", str, mag, hp);
  return 0;
}
