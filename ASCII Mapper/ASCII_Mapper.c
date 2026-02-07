#include <conio.h>
#include <ctype.h>
#include <stdio.h>
#define LIMIT 10
int main() {
  int x = 0, y = 0;
  char choice;
  printf("Starting from x0 and y0\n");
  while (1) {
    choice = getch();
    switch (toupper(choice)) {
    case 'W':
      if (y + 1 > LIMIT) {
        printf("You hit a wall!\n");
      } else {
        y++;
      }
      break;
    case 'S':
      if (y - 1 < -1 * LIMIT) {
        printf("You hit a wall!\n");
      } else {
        y--;
      }
      break;
    case 'D':
      if (x + 1 > LIMIT) {
        printf("You hit a wall!\n");
      } else {
        x++;
      }
      break;
    case 'A':
      if (x - 1 < -1 * LIMIT) {
        printf("You hit a wall!\n");
      } else {
        x--;
      }
      break;
    case 'Q':
      printf("You exited!\n");
      return 0;
    }
    printf("Now at: %dx %dy\n", x, y);
  }
}
