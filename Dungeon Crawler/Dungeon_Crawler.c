#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define DMG_P 20
#define DMG_A 10
#define DMG_B 50
#define DMG_C 20
void clear_buffer();
int main() {
  srand(time(NULL));
  int playerHP = 100, enemyHP, choice;
  bool hasKey = false, done = false;
  char grid[10][10] = {0}, misc;
  printf("Welcome to Dungeon Crawler!\n");
  printf("Find the key(K), avoid/kill enemies(E), and find the exit(E).Be "
         "careful, you take damage overtime. WASD-controls.\n");
  do {
    printf("Do you wish to play hard mode(1-yes, 0-no)? ");
    scanf("%d", &choice);
    clear_buffer();
    if (choice != 0 && choice != 1) {
      system("cls");
      printf("Wrong Input! Try again!\n");
    }
  } while (choice != 0 && choice != 1);
  printf("Loading the map...\n");
  for (int i = 0; i <= 2000000000; i++)
    ;
  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 10; j++) {
      if (rand() % 10 < 5) {
        grid[i][j] = 'X';
      } else {
        grid[i][j] = '.';
      }
    }
  }
  int xp = rand() % 10, yp = rand() % 10, xe, ye, xk, yk;
  grid[xp][yp] = 'P';
  do {
    xe = rand() % 10;
    ye = rand() % 10;
  } while (xe == xp && ye == yp);
  grid[xe][ye] = 'E';
  do {
    xk = rand() % 10;
    yk = rand() % 10;
  } while ((xk == xp && yk == yp) || (xk == xe && yk == ye));
  grid[xk][yk] = 'K';
  while (done == false) {
    system("cls");
    if (choice == 0) {
      printf("You picked normal mode! There is no fog on the map.\n");
      for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
          printf("%c ", grid[i][j]);
        }
        printf("\n");
      }
    } else {
      printf("You picked hard mode! There is fog on the map.\n");
      for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
          if (i == xp && j == yp) {
            printf("%c ", grid[i][j]);
          } else if (i == xp && j == yp + 1) {
            printf("%c ", grid[i][j]);
          } else if (i == xp && j == yp - 1) {
            printf("%c ", grid[i][j]);
          } else if (i == xp + 1 && j == yp) {
            printf("%c ", grid[i][j]);
          } else if (i == xp - 1 && j == yp) {
            printf("%c ", grid[i][j]);
          } else {
            printf("? ");
          }
        }
        printf("\n");
      }
    }
    printf("%d HP left. Where to go:", playerHP);
    const char move = getchar();
    clear_buffer();
    int outcome = 6;
    switch (toupper(move)) {
    case 'W':
      if (xp > 0 && grid[xp - 1][yp] == '.') {
        outcome = 0;
      } else if (xp > 0 && grid[xp - 1][yp] == 'X') {
        outcome = 1;
      } else if (xp > 0 && grid[xp - 1][yp] == 'K') {
        outcome = 2;
      } else if (xp > 0 && grid[xp - 1][yp] == 'E') {
        outcome = 3;
      } else if (xp == 0) {
        outcome = 4;
      }
      break;
    case 'S':
      if (xp < 9 && grid[xp + 1][yp] == '.') {
        outcome = 0;
      } else if (xp < 9 && grid[xp + 1][yp] == 'X') {
        outcome = 1;
      } else if (xp < 9 && grid[xp + 1][yp] == 'K') {
        outcome = 2;
      } else if (xp < 9 && grid[xp + 1][yp] == 'E') {
        outcome = 3;
      } else if (xp == 9) {
        outcome = 4;
      }
      break;
    case 'A':
      if (yp > 0 && grid[xp][yp - 1] == '.') {
        outcome = 0;
      } else if (yp > 0 && grid[xp][yp - 1] == 'X') {
        outcome = 1;
      } else if (yp > 0 && grid[xp][yp - 1] == 'K') {
        outcome = 2;
      } else if (yp > 0 && grid[xp][yp - 1] == 'E') {
        outcome = 3;
      } else if (yp == 0) {
        outcome = 4;
      }
      break;
    case 'D':
      if (yp < 9 && grid[xp][yp + 1] == '.') {
        outcome = 0;
      } else if (yp < 9 && grid[xp][yp + 1] == 'X') {
        outcome = 1;
      } else if (yp < 9 && grid[xp][yp + 1] == 'K') {
        outcome = 2;
      } else if (yp < 9 && grid[xp][yp + 1] == 'E') {
        outcome = 3;
      } else if (yp == 9) {
        outcome = 4;
      }
      break;
    case 'H':
      outcome = 5;
      break;
    default:;
    }
    if (outcome == 0) {
      printf("You moved!\n");
    } else if (outcome == 1) {
      const int enemyType = rand() % 3;
      if (enemyType == 0) {
        printf("The enemy is an archer!\n");
        enemyHP = 40;
        while (enemyHP > 0 && playerHP > 0) {
          printf("The archer shoots. Jump!\n");
          misc = getchar();
          clear_buffer();
          system("cls");
          if (toupper(misc) == 'W') {
            printf("You dodged the attack!\n");
          } else {
            printf("The archer shoot you for %d damage.\n", DMG_A);
            playerHP -= DMG_A;
          }
          if (playerHP <= 0) {
            printf("You died!\n");
            clear_buffer();
            return 0;
          }
          printf("Press q to attack!\n");
          misc = getchar();
          clear_buffer();
          system("cls");
          if (toupper(misc) == 'Q') {
            enemyHP -= DMG_P;
            printf("You attacked the archer.\n");
          } else if (toupper(misc) != 'Q') {
            printf("You failed to attack!\n");
          }
          if (enemyHP == 0) {
            printf("You killed the archer!\n");
            break;
          } else {
            printf("He has %d HP left!\n", enemyHP);
          }
        }
      } else if (enemyType == 1) {
        printf("The enemy is a Cavalry!\n");
        enemyHP = 60;
        while (enemyHP > 0 && playerHP > 0) {
          printf("The cavalry stabs you. Dodge!\n");
          misc = getchar();
          clear_buffer();
          system("cls");
          if (toupper(misc) == 'D') {
            printf("You dodged the stab!\n");
          } else {
            printf("The cavalry stabbed you for %d damage.\n", DMG_C);
            playerHP -= DMG_C;
          }
          if (playerHP <= 0) {
            printf("You died!\n");
            clear_buffer();
            return 0;
          }
          printf("Press q to attack!\n");
          misc = getchar();
          clear_buffer();
          system("cls");
          if (toupper(misc) == 'Q') {
            enemyHP -= DMG_P;
            printf("You attacked the cavalry.\n");
          } else if (toupper(misc) != 'Q') {
            printf("You failed to attack!\n");
          }
          if (enemyHP == 0) {
            printf("You killed the cavalry!\n");
            break;
          } else {
            printf("He has %d HP left!\n", enemyHP);
          }
        }
      } else if (enemyType == 2) {
        printf("BOSS BATTLE!!!\n");
        enemyHP = 100;
        while (enemyHP > 0 && playerHP > 0) {
          printf("The boss attacks you. Press the requested buttons!\n");
          int combo = 1;
          printf("JUMP!\n");
          misc = getchar();
          clear_buffer();
          system("cls");
          if (toupper(misc) == 'W') {
            printf("You jumped over his hand!\n");
          } else {
            combo = 0;
            printf("He slammed you for %d damage.\n", DMG_B);
            playerHP -= DMG_B;
            if (playerHP <= 0) {
              printf("You died!\n");
              clear_buffer();
              return 0;
            }
          }
          if (combo == 1) {
            printf("Dodge right!\n");
            misc = getchar();
            clear_buffer();
            system("cls");
            if (toupper(misc) == 'D') {
              printf("You dodged successfully!\n");
            } else {
              printf("He punched you for %d damage.\n", DMG_B);
              playerHP -= DMG_B;
              if (playerHP <= 0) {
                printf("You died!\n");
                clear_buffer();
                return 0;
              }
            }
          }
          printf("Press q to attack!\n");
          misc = getchar();
          clear_buffer();
          system("cls");
          if (toupper(misc) == 'Q') {
            enemyHP -= DMG_P;
            printf("You attacked the boss.\n");
          } else if (toupper(misc) != 'Q') {
            printf("You failed to attack!\n");
          }
          if (enemyHP == 0) {
            printf("You killed the bossy!\n");
            break;
          } else {
            printf("He has %d HP left!\n", enemyHP);
          }
        }
      }
    } else if (outcome == 2) {
      printf("You found the key!\n");
      hasKey = true;
    } else if (outcome == 3) {
      if (hasKey == true) {
        printf("You reached the exit!\n");
        done = true;
      } else {
        printf("You need the key!\n");
      }
    } else if (outcome == 4) {
      printf("Cannot go there!\n");
    } else if (outcome == 5) {
      if (playerHP == 100) {
        printf("Full HP. Can't heal!\n");
      } else {
        if (playerHP + 20 > 100) {
          playerHP = 100;
        } else {
          playerHP = playerHP + 20;
        }
        printf("Healed! %d HP remaining.\n", playerHP);
      }
    } else if (outcome == 6) {
      printf("Wrong Input!\n");
    }
    if (toupper(move) == 'W' && outcome != 4) {
      grid[xp - 1][yp] = 'P';
      grid[xp][yp] = '.';
      xp--;
    } else if (toupper(move) == 'S' && outcome != 4) {
      grid[xp + 1][yp] = 'P';
      grid[xp][yp] = '.';
      xp++;
    } else if (toupper(move) == 'A' && outcome != 4) {
      grid[xp][yp - 1] = 'P';
      grid[xp][yp] = '.';
      yp--;
    } else if (toupper(move) == 'D' && outcome != 4) {
      grid[xp][yp + 1] = 'P';
      grid[xp][yp] = '.';
      yp++;
    }
    if (playerHP <= 0) {
      system("cls");
      puts("You died! GAME OVER!");
      break;
    }
    if (done == false) {
      puts("Press enter to continue...");
      getchar();
    }
  }
  clear_buffer();
  return 0;
}
void clear_buffer() {
  int c;
  while ((c = getchar()) != '\n')
    ;
}
