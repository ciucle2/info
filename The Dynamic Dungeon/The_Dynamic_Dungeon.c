#include <ctype.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
  char name[20];
  int health;
  int damage;
  char pattern[6];
} Enemy;

typedef struct {
  char *inventory[5];
  char name[20];
  int health;
  int damage;
} Player;

typedef struct Room {
  char map[10][10];
  char name[30];
  char description[100];
} Room;

void clear_buffer();

int main() {
  srand(time(NULL));
  int class, score = 0, item_type, enemy_type, inv_count = 2;
  char dir_input, mov_input, inv_input;
  Player *player1;
  int px = -1, py = -1, x = 0, y = 0, used_pattern, out = 0;

  printf("The_Dynamic_Dungeon!!!\n\n");
  printf("Try to survive as long as you can!\n\n");
  printf("You can go into others rooms to find items that might help you, but "
         "be careful of enemies\n\n");
  printf("Press enter to continue...");
  clear_buffer();
  system("cls");
  printf("Movement controls: w-go up, s-go down, d-go right, a-go left\n");
  printf("Controls when fighting: w-jump, s-duck, d-dodge right, a-dodge left, "
         "q-attack, r-critical, f-block\n");
  printf("General controls: e-display invetory, (0-5)-select inventory item "
         "and view it, "
         "q-close invetory\n");
  printf("Press enter to continue...");
  clear_buffer();
  system("cls");

  player1 = (Player *)malloc(sizeof(Player));
  printf("Press enter to roll your class...");
  clear_buffer();
  system("cls");
  for (int i = 0; i < 10; i++) {
    player1->inventory[i] = NULL;
  }
  class = rand() % 3;
  switch (class) {
  case 0:
    player1->damage = 5;
    player1->health = 200;
    strcpy(player1->name, "Tank");
    player1->inventory[0] = "SHIELD!";
    player1->inventory[1] = "SCREAM!";
    break;
  case 1:
    player1->damage = 20;
    player1->health = 150;
    strcpy(player1->name, "Barbarian");
    player1->inventory[0] = "SLICE!";
    player1->inventory[1] = "WHIRPOOL!";
    break;
  case 2:
    player1->damage = 35;
    player1->health = 100;
    strcpy(player1->name, "Wizard");
    player1->inventory[0] = "ABRACADABRA!";
    player1->inventory[1] = "TIME REVERT!";
    break;
  }
  printf("You rolled %s.\n", player1->name);
  printf("You have %d base damage, %d base health, and 2 unique moves.\n",
         player1->damage, player1->health);
  printf("Press enter to continue...");
  clear_buffer();
  system("cls");

  while (player1->health > 0) {

    printf("The area is loading...\n");
    for (int i = 0; i < INT_MAX / 2; i++)
      ;
    Room *starting_area;
    starting_area = (Room *)malloc(sizeof(Room));
    /*if (out == 1) {
      starting_area->north = starting_area;
    } else {
      starting_area->north = NULL;
    }
    if (out == 2) {
      starting_area->south = starting_area;
    } else {
      starting_area->south = NULL;
    }
    if (out == 3) {
      starting_area->east = starting_area;
    } else {
      starting_area->east = NULL;
    }
    if (out == 4) {
      starting_area->west = starting_area;
    } else {
      starting_area->west = NULL;
      }*/
    strcpy(starting_area->name, "Starting area");
    strcpy(starting_area->description,
           "The starting area. This is where you spawn");
    for (int i = 0; i < 10; i++) {
      for (int j = 0; j < 10; j++) {
        if (rand() % 10 < 4) {
          starting_area->map[i][j] = 'X';
        } else {
          starting_area->map[i][j] = '.';
        }
        if ((starting_area->map[i][j] != 'X') && ((rand() % 10) < 2)) {
          starting_area->map[i][j] = 'I';
        }
      }
    }
    if (out == 0) {
      px = rand() % 10;
      py = rand() % 10;
      starting_area->map[py][px] = 'P';
    } else if (out == 1) {
      py = 9;
      starting_area->map[py][px] = 'P';
    } else if (out == 2) {
      py = 0;
      starting_area->map[py][px] = 'P';
    } else if (out == 3) {
      px = 0;
      starting_area->map[py][px] = 'P';
    } else if (out == 4) {
      px = 9;
      starting_area->map[py][px] = 'P';
    }

    out = 0;
    printf("Room name: %s\n", starting_area->name);
    printf("Room description: %s\n\n\n", starting_area->description);
    while (!out) {
      x = 0, y = 0;
      for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
          printf("%c ", starting_area->map[i][j]);
        }
        printf("\n");
      }
      if (py + y < 0) {
        out = 1;
        break;
      } else if (py + y > 9) {
        out = 2;
        break;
      } else if (px + x > 9) {
        out = 3;
        break;
      } else if (px + x < 0) {
        out = 4;
        break;
      }
      printf("\nWhat will you do? ");
      dir_input = getchar();
      clear_buffer();
      system("cls");
      switch (toupper(dir_input)) {
      case 'W':
        y = -1;
        break;
      case 'S':
        y = 1;
        break;
      case 'D':
        x = 1;
        break;
      case 'A':
        x = -1;
        break;
      case 'E':
        printf("Invetory opened\n");
        printf("Enter (0-9) to select an item or press q to close inventory");
        inv_input = getchar();
        clear_buffer();
        switch (inv_input) {
        case '0':
          if (player1->inventory[0] != NULL) {
            printf("Description: %s\n", player1->inventory[0]);
          }
          break;
        case '1':
          if (player1->inventory[1] != NULL) {
            printf("Description: %s\n", player1->inventory[1]);
          }
          break;
        case '2':
          if (player1->inventory[2] != NULL) {
            printf("Description: %s\n", player1->inventory[2]);
          }
          break;
        case '3':
          if (player1->inventory[3] != NULL) {
            printf("Description: %s\n", player1->inventory[3]);
          }
          break;
        case '4':
          if (player1->inventory[4] != NULL) {
            printf("Description: %s\n", player1->inventory[4]);
          }
          break;
        case 'Q':
          printf("You closed your inventory\n");
        }
      }
      if (starting_area->map[py + y][px + x] == 'I') {
        item_type = rand() % 50;
        if (item_type < 35) {
          if (inv_count < 5) {
            printf("You found a healing potion\n");
            player1->inventory[inv_count] = "HEALING POTION!";
            inv_count++;
          } else {
            printf("Inventory full\n");
          }
        } else if (item_type < 45) {
          if (inv_count < 5) {
            printf("You found an armor\n");
            player1->health += 15;
            player1->inventory[inv_count] = "ARMOR!";
            inv_count++;
          } else {
            printf("Inventory full\n");
          }
        } else {
          if (inv_count < 5) {
            printf("You found a RARE damage buff\n");
            player1->damage += 20;
            player1->inventory[inv_count] = "DAMAGE BUFF!";
            inv_count++;
          } else {
            printf("Inventory full\n");
          }
        }
      }
      if (starting_area->map[py + y][px + x] == 'X') {
        used_pattern = 0;
        Enemy *enemy1;
        enemy1 = (Enemy *)malloc(sizeof(Enemy));
        enemy_type = rand() % 5;
        switch (enemy_type) {
        case 0:
          strcpy(enemy1->name, "Goblin");
          enemy1->damage = 10;
          enemy1->health = 80;
          for (int i = 0; i < 2; i++) {
            enemy1->pattern[i] = rand() % 5;
            used_pattern++;
          }
          break;
        case 1:
          strcpy(enemy1->name, "King Goblin");
          enemy1->damage = 20;
          enemy1->health = 150;
          for (int i = 0; i < 3; i++) {
            used_pattern++;
            enemy1->pattern[i] = rand() % 5;
          }
          break;
        case 2:
          strcpy(enemy1->name, "Dinosaur");
          enemy1->damage = 40;
          enemy1->health = 200;
          for (int i = 0; i < 3; i++) {
            used_pattern++;
            enemy1->pattern[i] = rand() % 5;
          }
          break;
        case 3:
          strcpy(enemy1->name, "Cyborg");
          enemy1->damage = 50;
          enemy1->health = 250;
          for (int i = 0; i < 4; i++) {
            used_pattern++;
            enemy1->pattern[i] = rand() % 5;
          }
          break;
        case 4:
          strcpy(enemy1->name, "Iron Man Boss");
          enemy1->damage = 80;
          enemy1->health = 350;
          for (int i = 0; i < 6; i++) {
            used_pattern++;
            enemy1->pattern[i] = rand() % 5;
          }
          break;
        }
        system("cls");
        printf("You are fighting the %s\n", enemy1->name);
        while (enemy1->health > 0 || player1->health > 0) {
          if (enemy1->health <= 0) {
            printf("You killed the %s\n", enemy1->name);
            break;
          } else if (player1->health <= 0) {
            printf("You died fighting the %s\nFinal score %d", enemy1->name,
                   score);
            getchar();
            return 0;
          } else {
            for (int i = 0; i < used_pattern; i++) {
              switch (enemy1->pattern[i]) {
              case 0:
                printf("Jump!\n");
                mov_input = getchar();
                clear_buffer();
                if (toupper(mov_input) == 'W') {
                  printf("You didnt get hit\n");
                } else {
                  player1->health -= enemy1->damage;
                  printf("The %s managed to attack you for %d health. %d "
                         "Health remaining\n",
                         enemy1->name, enemy1->damage, player1->health);
                }
                break;
              case 1:
                printf("Duck!\n");
                mov_input = getchar();
                clear_buffer();
                if (toupper(mov_input) == 'S') {
                  printf("You didnt get hit\n");
                } else {
                  player1->health -= enemy1->damage;
                  printf("The %s managed to attack you for %d health. %d "
                         "Health remaining\n",
                         enemy1->name, enemy1->damage, player1->health);
                }
                break;
              case 2:
                printf("Dodge right!\n");
                mov_input = getchar();
                clear_buffer();
                if (toupper(mov_input) == 'D') {
                  printf("You didnt get hit\n");
                } else {
                  player1->health -= enemy1->damage;
                  printf("The %s managed to attack you for %d health. %d "
                         "Health remaining\n",
                         enemy1->name, enemy1->damage, player1->health);
                }
                break;
              case 3:
                printf("Dodge left!\n");
                mov_input = getchar();
                clear_buffer();
                if (toupper(mov_input) == 'A') {
                  printf("You didnt get hit\n");
                } else {
                  player1->health -= enemy1->damage;
                  printf("The %s managed to attack you for %d health. %d "
                         "Health remaining\n",
                         enemy1->name, enemy1->damage, player1->health);
                }
                break;
              case 4:
                printf("Parry!\n");
                mov_input = getchar();
                clear_buffer();
                if (toupper(mov_input) == 'F') {
                  printf("You didnt get hit\n");
                } else {
                  player1->health -= enemy1->damage;
                  printf("The %s managed to attack you for %d health. %d "
                         "Health remaining\n",
                         enemy1->name, enemy1->damage, player1->health);
                }
                break;
              }
            }
            printf("It's time for you to attack the %s\n", enemy1->name);
            mov_input = getchar();
            clear_buffer();
            switch (toupper(mov_input)) {
            case 'Q':
              enemy1->health -= player1->damage;
              printf("You did %d damage. The %s has %d health remaining\n",
                     player1->damage, enemy1->name, enemy1->health);
              break;
            case 'R':
              if (rand() % 10 < 3) {
                enemy1->health -= player1->damage * 2;
                printf("You did %d critical damage. The %s has %d health "
                       "remaining\n",
                       player1->damage, enemy1->name, enemy1->health);
              } else {
                enemy1->health -= player1->damage;
                printf("You did %d normal damage. The %s has %d health "
                       "remaining\n",
                       player1->damage, enemy1->name, enemy1->health);
              }
              break;
            default:
              printf("You failed to hit the %s. He still has %d health "
                     "remaining\n",
                     enemy1->name, enemy1->health);
              break;
            }
          }
        }
        free(enemy1);
      }
      starting_area->map[py + y][px + x] = 'P';
      starting_area->map[py][px] = '.';
      px += x;
      py += y;
      score++;
    }
    free(starting_area);
  }
  free(player1);
  getchar();
  return 0;
}

void clear_buffer() {
  int c;
  while ((c = getchar()) != '\n')
    ;
}
