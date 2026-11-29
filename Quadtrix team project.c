#include <stdio.h>
#include <stdbool.h>

/* Tic-Tac-Toe: two player console game
   Menu, instructions, scoring and restart added.
*/
void showMenu() {
    printf("\n========== TIC-TAC-TOE ==========\n");
    printf("  1. Play Game\n");
    printf("  2. How to Play\n");
    printf("  3. View Scoreboard\n");
    printf("  4. Exit\n");
    printf("=================================\n");
}

void showInstructions() {
    printf("\n------------ HOW TO PLAY ------------\n");
    printf("1. Two players play on a 3x3 board.\n");
    printf("2. Player X goes first, then Player O.\n");
    printf("3. Each cell has a number from 1 to 9:\n");
    printf("      1 | 2 | 3\n");
    printf("      4 | 5 | 6\n");
    printf("      7 | 8 | 9\n");
    printf("4. Enter the number of the cell you want.\n");
    printf("5. Three in a row, column or diagonal wins.\n");
    printf("6. If all 9 cells are filled and nobody wins, it is a draw.\n");
    printf("7. Enter 0 during a game to go back to the menu.\n");
    printf("-------------------------------------\n");
}

/* scores[0] = X wins, scores[1] = O wins, scores[2] = draws */
void showScores(int scores[]) {
    printf("\n--------- SCOREBOARD ---------\n");
    printf("  Player X wins : %d\n", scores[0]);
    printf("  Player O wins : %d\n", scores[1]);
    printf("  Draws         : %d\n", scores[2]);
    printf("------------------------------\n");
}

// Put numbers 1 to 9 back in the cells for a new game
void resetBoard(char board[3][3]) {
    char number = '1';
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = number;
            number++;
        }
    }
}

// Function to draw the framed Tic-Tac-Toe board
void drawBoard(char board[3][3]) {
    printf("\n+---+---+---+\n");
    for (int i = 0; i < 3; i++) {
        printf("| %c | %c | %c |\n", board[i][0], board[i][1], board[i][2]);
        printf("+---+---+---+\n");
    }
    printf("\n");
}

/* Reads a number from the user.
   Returns -1 if the input is not a valid number. */
int readNumber() {
    int number;
    char ch;

    if (scanf("%d", &number) != 1) {
        ch = getchar();
        while (ch != '\n' && ch != EOF) {   // clear the wrong input
            ch = getchar();
        }
        return -1;
    }
    ch = getchar();
    while (ch != '\n' && ch != EOF) {       // clear anything typed after the number
        ch = getchar();
    }
    return number;
}

// Function to place a mark on the board
bool makeMove(char board[3][3], int choice, char player) {
    if (choice < 1 || choice > 9) {
        return false;
    }

    int row = (choice - 1) / 3;
    int col = (choice - 1) % 3;

    // Check if the cell is already taken
    if (board[row][col] == 'X' || board[row][col] == 'O') {
        return false;
    }

    board[row][col] = player;
    return true;
}

// Function to check for a win
bool checkWin(char board[3][3], char player) {
    // Check rows and columns
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player)
            return true;
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player)
            return true;
    }

    // Check diagonals
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player)
        return true;
    if (board[0][2] == player && board[1][1] == player && board[2][0] == player)
        return true;

    return false;
}

// Function to check for a draw
bool checkDraw(char board[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] != 'X' && board[i][j] != 'O') {
                return false; // At least one empty cell remains
            }
        }
    }
    return true;
}

/* Plays one or more rounds. Scores are updated through the scores array.
   Returns to the menu if the player enters 0 or chooses not to play again. */
void playGame(char board[3][3], int scores[]) {
    char currentPlayer;
    char again;
    int choice;
    bool playAgain = true;

    while (playAgain) {
        resetBoard(board);
        currentPlayer = 'X';
        bool gameOver = false;

        printf("\n*** NEW GAME ***\n");

        while (!gameOver) {
            drawBoard(board);
            printf("Player %c, enter a slot number (1-9) or 0 for menu: ", currentPlayer);
            choice = readNumber();

            if (choice == 0) {
                printf("\nGame stopped. Returning to the menu.\n");
                return;
            }
            if (choice == -1) {
                printf("Invalid input. Please enter a number.\n");
                continue;
            }
            if (!makeMove(board, choice, currentPlayer)) {
                printf("Invalid move! Spot already taken or out of range. Try again.\n");
                continue;
            }

            if (checkWin(board, currentPlayer)) {
                drawBoard(board);
                printf("*** Player %c wins! ***\n", currentPlayer);
                if (currentPlayer == 'X') {
                    scores[0]++;
                } else {
                    scores[1]++;
                }
                gameOver = true;
            } else if (checkDraw(board)) {
                drawBoard(board);
                printf("*** It's a draw! ***\n");
                scores[2]++;
                gameOver = true;
            } else {
                // Switch player
                currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
            }
        }

        showScores(scores);

        // Restart option
        again = ' ';
        while (again != 'y' && again != 'n') {
            printf("Play again? (y/n): ");
            scanf(" %c", &again);
            if (again == 'Y') again = 'y';
            if (again == 'N') again = 'n';
            if (again != 'y' && again != 'n') {
                printf("Please enter y or n.\n");
            }
        }
        // clear the rest of the line
        char ch = getchar();
        while (ch != '\n' && ch != EOF) {
            ch = getchar();
        }
        if (again == 'n') {
            playAgain = false;
        }
    }
}

int main(void) {
    char board[3][3];
    int scores[3] = {0, 0, 0};
    int choice;

    printf("Welcome to Tic-Tac-Toe!\n");

    do {
        showMenu();
        printf("Enter your choice (1-4): ");
        choice = readNumber();

        switch (choice) {
            case 1:
                playGame(board, scores);
                break;
            case 2:
                showInstructions();
                break;
            case 3:
                showScores(scores);
                break;
            case 4:
                showScores(scores);
                printf("\nThanks for playing. Goodbye!\n");
                break;
            default:
                printf("\nInvalid choice! Enter a number from 1 to 4.\n");
        }
    } while (choice != 4);

    return 0;
}
