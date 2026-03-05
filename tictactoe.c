#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 10
#define MIN_SIZE 3

void initBoard(int);
void dispBoard(int);
void playerMove(int, char);
void compMove(int);
char checkWin(int);
int checkDraw(int);
void updateScore(char);

char gameBoard[MAX_SIZE][MAX_SIZE];

int main() {
  int size = 3;
  const char p1 = 'X';
  const char p2 = 'O';
  char playAgain = 'y';
  char mode = 'f';

  srand(time(NULL));

  printf("Let's play tic tac toe!");
  printf("\nWhat should the grid size be? (3-10): ");
  scanf(" %d", &size);
  while (size > MAX_SIZE || size < MIN_SIZE) {
    printf("\nInvalid size. Try again (3-10): ");
    scanf(" %d", &size);
  }
  printf("\nDo you want to play with a friend or with a computer? (f,c): ");
  scanf(" %c", &mode);
  // loop input scan if invalid input
  while (mode != 'f' && mode != 'c') {
    printf("\nInvalid selection. Try again (f,c): ");
    scanf(" %c", &mode);
  }
  printf(
      "\nThe %dx%d playing grid is below. The bottom left of "
      "the grid is considered (0,0).\n",
      size, size);

  while (playAgain == 'y') {
    initBoard(size);
    dispBoard(size);
    while (checkWin(size) == ' ' && checkDraw(size) == 0) {
      playerMove(size, p1);
      dispBoard(size);
      if (checkWin(size) != ' ') break;
      if (checkDraw(size) == 1) break;
      if (mode == 'f') {
        playerMove(size, p2);
      } else {
        compMove(size);
      }
      dispBoard(size);
    }
    if (checkWin(size) != ' ') {
      printf("\n%c wins!\n", checkWin(size));
    } else {
      printf("\nIts a draw!\n");
    }
    printf("Play again? (y/n): ");
    scanf(" %c", &playAgain);
    updateScore(checkWin(size));
  }
  return 0;
}

void initBoard(int size) {
  // fill gameboard with empty spaces
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      gameBoard[i][j] = ' ';
    }
  }
}

void dispBoard(int size) {
  // print gameboard backwards to abide by 0,0 origin in bottom left
  printf("\n");
  for (int i = size - 1; i >= 0; i--) {
    for (int j = 0; j < size; j++) {
      printf(" %c", gameBoard[i][j]);
      if (j < size - 1) {
        printf(" |");
      }
    }
    printf("\n ");
    if (i > 0) {
      for (int i = 0; i < size; i++) {
        printf("---");
      }
    }
    printf("\n");
  }
}

void playerMove(int size, char p) {
  int coord[2];
  printf(
      "\nPlayer %c, please enter a coordinate for your next move in the form "
      "[x,y]: ",
      p);
  scanf("%d,%d", &coord[0], &coord[1]);
  // loop input scan if invalid input
  while (
      (coord[0] < 0 || coord[0] >= size || coord[1] < 0 || coord[1] >= size) ||
      gameBoard[coord[1]][coord[0]] != ' ') {
    printf("\nInvalid coordinate. Enter again: ");
    scanf("%d,%d", &coord[0], &coord[1]);
  }
  gameBoard[coord[1]][coord[0]] = p;
}

char checkWin(int size) {
  int p1score = 0;
  int p2score = 0;
  // Check horizontal win condition
  for (int i = size - 1; i >= 0; i--) {
    for (int j = 0; j < size; j++) {
      if (gameBoard[i][j] == 'X') {
        p1score++;
      } else if (gameBoard[i][j] == 'O') {
        p2score++;
      }
    }
    if (p1score == size) {
      return 'X';
    } else if (p2score == size) {
      return 'O';
    }
    // reset score for next check
    p1score = 0;
    p2score = 0;
  }
  // check descending diagonal win condition
  for (int i = size - 1; i >= 0; i--) {
    for (int j = 0; j < size; j++) {
      if ((j + i == size - 1) && (gameBoard[i][j] == 'X')) {
        p1score++;
      } else if ((j + i == size - 1) && (gameBoard[i][j] == 'O')) {
        p2score++;
      }
    }
  }
  if (p1score == size) {
    return 'X';
  } else if (p2score == size) {
    return 'O';
  }
  // reset score for next check
  p1score = 0;
  p2score = 0;
  // check ascending diagonal win condition
  for (int i = size - 1; i >= 0; i--) {
    for (int j = 0; j < size; j++) {
      if ((j - i == 0) && (gameBoard[i][j] == 'X')) {
        p1score++;
      } else if ((j - i == 0) && (gameBoard[i][j] == 'O')) {
        p2score++;
      }
    }
  }
  if (p1score == size) {
    return 'X';
  } else if (p2score == size) {
    return 'O';
  }
  // reset score for next check
  p1score = 0;
  p2score = 0;
  // check vertical win condition
  for (int i = size - 1; i >= 0; i--) {
    for (int j = 0; j < size; j++) {
      if (gameBoard[j][i] == 'X') {
        p1score++;
      } else if (gameBoard[j][i] == 'O') {
        p2score++;
      }
    }
    if (p1score == size) {
      return 'X';
    } else if (p2score == size) {
      return 'O';
    }
    // reset score for next check
    p1score = 0;
    p2score = 0;
  }
  // other checks did not succeed, there must be no winner yet
  return ' ';
}

int checkDraw(int size) {
  // check if any spaces are still open
  for (int i = size - 1; i >= 0; i--) {
    for (int j = 0; j < size; j++) {
      // if open space is found...
      if (gameBoard[i][j] == ' ') return 0;
    }
  }
  // if no open spaces found...
  return 1;
}

void updateScore(char p) {
  // increment player score based on input char
  static int p1score = 0;
  static int p2score = 0;
  if (p == 'X')
    p1score++;
  else if (p == 'O')
    p2score++;
  printf("\nScore X = %d\nScore O = %d\n", p1score, p2score);
}

void compMove(int size) {
  int p1score = 0;
  int p2score = 0;
  int emptyCoord[2] = {0, 0};
  int canPlay = 0;
  int canWin = 0;
  // loop through the whole sequence at least once to check ensure winning move
  // priority
  printf("\nThe computer makes its move.\n");
  for (int z = 0; z <= 1; z++) {
    // Check horizontal win condition
    for (int i = size - 1; i >= 0; i--) {
      for (int j = 0; j < size; j++) {
        if (gameBoard[i][j] == 'O') {
          p2score++;
        } else if (gameBoard[i][j] == 'X') {
          p1score++;
        } else {
          // store last scanned empty space
          emptyCoord[0] = j;
          emptyCoord[1] = i;
          canPlay = 1;
        }
      }
      // if the computer can win this play, flag it
      if (p2score == size - 1) canWin = 1;
      if ((p2score == size - 1) && (canPlay == 1) && (z == 1)) {
        gameBoard[emptyCoord[1]][emptyCoord[0]] = 'O';
        printf("\nComputer: I win!\n");
        return;
      } else if ((p1score == size - 1) && (canPlay == 1) && (z == 1) &&
                 (canWin != 1)) {
        gameBoard[emptyCoord[1]][emptyCoord[0]] = 'O';
        printf("\nComputer: Nice try!\n");
        return;
      }
      // reset score for next check
      p1score = 0;
      p2score = 0;
      canPlay = 0;
    }
    // check descending diagonal win condition
    for (int i = size - 1; i >= 0; i--) {
      for (int j = 0; j < size; j++) {
        if ((j + i == size - 1) && (gameBoard[i][j] == 'O')) {
          p2score++;
        } else if ((j + i == size - 1) && (gameBoard[i][j] == 'X')) {
          p1score++;
        } else if ((j + i == size - 1) && ((gameBoard[i][j] == ' '))) {
          // store last scanned empty space
          emptyCoord[0] = j;
          emptyCoord[1] = i;
          canPlay = 1;
        }
      }
    }
    // if the computer can win this play, flag it
    if (p2score == size - 1) canWin = 1;
    if ((p2score == size - 1) && (canPlay == 1) && (z == 1)) {
      gameBoard[emptyCoord[1]][emptyCoord[0]] = 'O';
      printf("\nComputer: I win!\n");
      return;
    } else if ((p1score == size - 1) && (canPlay == 1) && (z == 1) &&
               (canWin != 1)) {
      gameBoard[emptyCoord[1]][emptyCoord[0]] = 'O';
      printf("\nComputer: Nice try!\n");
      return;
    }
    // reset score for next check
    p1score = 0;
    p2score = 0;
    canPlay = 0;
    // check ascending diagonal win condition
    for (int i = size - 1; i >= 0; i--) {
      for (int j = 0; j < size; j++) {
        if ((j - i == 0) && (gameBoard[i][j] == 'O')) {
          p2score++;
        } else if ((j - i == 0) && (gameBoard[i][j] == 'X')) {
          p1score++;
        } else if ((j - i == 0) && (gameBoard[i][j] == ' ')) {
          // store last scanned empty space
          emptyCoord[0] = j;
          emptyCoord[1] = i;
          canPlay = 1;
        }
      }
    }
    // if the computer can win this play, flag it
    if (p2score == size - 1) canWin = 1;
    if ((p2score == size - 1) && (canPlay == 1) && (z == 1)) {
      gameBoard[emptyCoord[1]][emptyCoord[0]] = 'O';
      printf("\nComputer: I win!\n");
      return;
    } else if ((p1score == size - 1) && (canPlay == 1) && (z == 1) &&
               (canWin != 1)) {
      gameBoard[emptyCoord[1]][emptyCoord[0]] = 'O';
      printf("\nComputer: Nice try!\n");
      return;
    }
    // reset score for next check
    p1score = 0;
    p2score = 0;
    canPlay = 0;
    // check vertical win condition
    for (int i = size - 1; i >= 0; i--) {
      for (int j = 0; j < size; j++) {
        if (gameBoard[j][i] == 'O') {
          p2score++;
        } else if (gameBoard[j][i] == 'X') {
          p1score++;
        } else {
          // store last scanned empty space
          emptyCoord[0] = i;
          emptyCoord[1] = j;
          canPlay = 1;
        }
      }
      // if the computer can win this play, flag it
      if (p2score == size - 1) canWin = 1;
      if ((p2score == size - 1) && (canPlay == 1) && (z == 1)) {
        gameBoard[emptyCoord[1]][emptyCoord[0]] = 'O';
        printf("\nComputer: I win!\n");
        return;
      } else if ((p1score == size - 1) && (canPlay == 1) && (z == 1) &&
                 (canWin != 1)) {
        gameBoard[emptyCoord[1]][emptyCoord[0]] = 'O';
        printf("\nComputer: Nice try!\n");
        return;
      }
      // reset score for next check
      p1score = 0;
      p2score = 0;
      canPlay = 0;
    }
  }
  // if the computer cannot win or block, make a random move
  do {
    emptyCoord[0] = rand() % 3;
    emptyCoord[1] = rand() % 3;
    if (gameBoard[emptyCoord[1]][emptyCoord[0]] == ' ') {
      gameBoard[emptyCoord[1]][emptyCoord[0]] = 'O';
      return;
    }
  } while (gameBoard[emptyCoord[1]][emptyCoord[0]] != ' ');
}