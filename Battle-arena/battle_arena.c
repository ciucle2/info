#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAXPLAYERHP 100
#define HEAL 30
#define DAMAGE 50
#define GOBLINGDAMAGE 20
int main() {
  int playerhp = MAXPLAYERHP, goblinhp = 500, choice = 0, random;
  srand(time(0));
  printf("Goblin starting HP: %d\nYour starting HP: %d\n", goblinhp, playerhp);
  while (1) {
    if (playerhp <= 0 || goblinhp <= 0) {
      break;
    }
    random = (rand() % 100) + 1;
    printf("\nWhat will you do (1-Attack, 2-Heal, 3-Run): ");
    do {
      scanf("%d", &choice);
      if (choice == 1 || choice == 2 || choice == 3) {
        break;
      }
      printf("Please enter a correct value: ");
    } while (1);
    if (choice == 3) {
      printf("You ran away from the goblin!\n");
      getch();
      return 0;
    } else if (choice == 2) {
      if ((playerhp + HEAL) > MAXPLAYERHP) {
        playerhp = MAXPLAYERHP;
        printf("You healed, and your HP is MAX!\n");
      } else {
        playerhp += HEAL;
        printf("You healed, and your HP is %d\n", playerhp);
      }
    } else if (choice == 1) {
      if (random > 80) {
        goblinhp -= DAMAGE * 2;
        printf("You dealt a critical strike and did double damage, Gobling HP: "
               "%d\n",
               goblinhp);
      } else {
        goblinhp -= DAMAGE;
        printf("You attacked! Goblin HP: %d\n", goblinhp);
      }
    }
    if (goblinhp > 0) {
      playerhp -= GOBLINGDAMAGE;
      printf("The Goblin attacked you. HP left: %d\n", playerhp);
    }
  }
  if (playerhp > 0) {
    printf("You defeated the goblin.\n");
  } else if (goblinhp > 0) {
    printf("The goblin defeated you.\n");
  } else {
    printf("You and the goblin died.\n");
  }
  getch();
  return 0;
}
