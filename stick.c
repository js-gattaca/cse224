#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

void print_pile(int n);
int get_num_sticks(int argc, char **argv);
void computer_turn(int *num_of_sticks);
void user_turn(int *num_of_sticks);
void get_user_input(int *num_of_sticks);
void game(int num_of_sticks);

int main(int argc, char **argv) {
  int num_of_sticks;
  num_of_sticks = get_num_sticks(argc, argv);
  printf("Initial pile: ");
  print_pile(num_of_sticks);
  game(num_of_sticks);

  return EXIT_SUCCESS;
}

void print_pile(int n) {
  for (int i = 0; i < n; i++) {
    printf("|");
  }
  printf(" (%d)\n", n);
}

void get_user_input(int *num_of_sticks) {
  char buffer[50];
  char extra;
  printf("How many sticks would you like to play with? ");
  while (true) {
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
      printf("Invalid input.\n");
      exit(EXIT_FAILURE);
    }

    if ((sscanf(buffer, "%d %c", num_of_sticks, &extra) == 1) &&
        (*num_of_sticks >= 10)) {
      break;
    }
    printf("Must be a valid integer, at least 10\n");
    printf("How many sticks would you like to play with? ");
  }
}

int get_num_sticks(int argc, char **argv) {
  printf("Welcome to my matchstick game!\n");
  int num_of_sticks;
  char extra;
  if (argc == 2) {
    if ((sscanf(argv[1], "%d %c", &num_of_sticks, &extra) != 1) ||
        (num_of_sticks < 10)) {
      printf("Invalid argument.\n");
      printf("Must be a valid integer, at least 10\n");
      get_user_input(&num_of_sticks);
    }
  } else {
    get_user_input(&num_of_sticks);
  }
  printf("We will be playing with %d of stick(s)\n", num_of_sticks);
  printf("The user will go first.\n");
  printf("Each turn, a player can take 1, 2 or 3 sticks\n");
  printf("Whoever takes the last stick wins.\n");
  printf("Good luck!\n");
  return num_of_sticks;
}

void computer_turn(int *num_of_sticks) {
  int pick = *num_of_sticks % 4;
  if (pick == 0 || pick == 1) {
    printf("I take 1 stick\n");
    (*num_of_sticks)--;
  } else {
    printf("I take %d sticks\n", pick);
    *num_of_sticks = *num_of_sticks - pick;
  }
  printf("Remaining pile: ");
  print_pile(*num_of_sticks);
}

void user_turn(int *num_of_sticks) {
  char buffer[50];
  int pick;
  char extra;
  printf("How many sticks do you take (1-3)? ");
  while (true) {
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
      printf("Invalid input.\n");
      exit(EXIT_FAILURE);
    }

    if ((sscanf(buffer, "%d %c", &pick, &extra) == 1) && (pick >= 1) &&
        (pick <= 3)) {
      if (pick > *num_of_sticks) {
        printf("Invalid. You can only take up %d sticks.\n", *num_of_sticks);
      } else {
        *num_of_sticks = *num_of_sticks - pick;
        break;
      }
    } else {
      printf("Invalid.\n");
    }
    printf("How many sticks do you take (1-3)? ");
  }
  printf("Remaining pile: ");
  print_pile(*num_of_sticks);
}

void game(int num_of_sticks) {
  while (true) {
    user_turn(&num_of_sticks);
    if (num_of_sticks == 0) {
      printf("You win!\n");
      break;
    }
    computer_turn(&num_of_sticks);
    if (num_of_sticks == 0) {
      printf("I win!\n");
      break;
    }
  }
}
