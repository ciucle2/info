#include <stdio.h>

#define BIG_POTION 100
#define SMALL_POTION 50
int main() {
  int playerGold = 500, smallPotion = 0, bigPotion = 0, total = 0;
  printf("How many small potions  do you want? ");
  scanf(" %d", &smallPotion);
  printf("How many big potions do you want? ");
  scanf(" %d", &bigPotion);
  if (smallPotion + bigPotion > 5) {
    total = (smallPotion * SMALL_POTION + bigPotion * BIG_POTION) * 1.10;
  } else {
    total = smallPotion * SMALL_POTION + bigPotion * BIG_POTION;
  }
  if (playerGold >= total) {
    printf("Transaction complete! Remaining gold: %d", playerGold - total);
  } else {
    printf("You need %d more gold", total - playerGold);
  }
  return 0;
}
