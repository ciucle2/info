#include <stdio.h>

#define L 10

int main() {
  for (int i = 0; i < L; i++) {
    for (int j = 0; j < L; j++) {
      if (j == i) {
        putchar('\\');
      } else if (i + j == L - 1) {
        putchar('/');
      } else {
        putchar('*');
      }
    }
    putchar('\n');
  }
}
