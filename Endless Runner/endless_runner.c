#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define COST 3
int main() {
  int distance = 0, stamina = 10, obstacle = 0;
  char d;
  printf("Controls for the game: w-jump, s-duck, d-dash.\n\n");
  srand(time(0));
  while (1) {
    obstacle = rand() % 4;
    switch (obstacle) {
    case 1:
      if (stamina > 0) {
        printf("Low rock. JUMP!\n");
        d = getchar();
        getchar();
        if (toupper(d) == 'W') {
          distance++;
          printf("You jumped over the rock.\n");
        } else if (toupper(d) == 'D' && stamina > 2) {
          distance += COST;
          stamina -= COST;
          printf("You dashed!\n");
        } else if (toupper(d) == 'S') {
          printf("You can't duck a rock. GAME OVER! Score: %d.\n", distance);
          return 0;
        } else {
          printf("GAME OVER! Score: %d.\n", distance);
          return 0;
        }
      } else {
        printf("Out of stamina. GAME OVER! Score: %d\n.", distance);
        return 0;
      }
      break;
    case 2:
      if (stamina > 0) {
        printf("High Branch. DUCK!\n");
        d = getchar();
        getchar();
        if (toupper(d) == 'S') {
          distance++;
          printf("You ducked under the branch.\n");
        } else if (toupper(d) == 'D' && stamina > 2) {
          distance += COST;
          stamina -= COST;
          printf("You dashed.\n");
        } else if (toupper(d) == 'W') {
          printf("You hit your head. GAME OVER! Score: %d.\n", distance);
          return 0;
        } else {
          printf("GAME OVER! Score: %d.\n", distance);
          return 0;
        }
      } else {
        printf("Out of stamina. GAME OVER! Score: %d\n.", distance);
        return 0;
      }
      break;
    case 3:
      if (stamina > 0) {
        printf("Pit. JUMP!\n");
        d = getchar();
        getchar();
        if (toupper(d) == 'W') {
          distance++;
          printf("You jumped over the pit.\n");
        } else if (toupper(d) == 'D' && stamina > 2) {
          distance += COST;
          stamina -= COST;
          printf("You dashed.\n");
        } else if (toupper(d) == 'S') {
          printf("You fell in. GAME OVER! Score: %d.\n", distance);
          return 0;
        } else {
          printf("GAME OVER! Score: %d.\n", distance);
          return 0;
        }
      } else {
        printf("Out of stamina. GAME OVER! Score: %d\n.", distance);
        return 0;
      }
      break;
    }
    if (stamina < 10) {
      stamina++;
    }
  }
  return 0;
}
