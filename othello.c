#include <stdio.h>
#define SIZE 8
char board[SIZE][SIZE];
// Directions: up, down, left, right and diagonals
int dr[] = {-1, 1, 0, 0, -1, -1, 1, 1};
int dc[] = {0, 0, -1, 1, -1, 1, -1, 1};

// Initialize the board
void initializeBoard() {
    int i, j;

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = '.';
        }
    }
    board[3][3] = 'W';
    board[3][4] = 'B';
    board[4][3] = 'B';
    board[4][4] = 'W';
}

// Display the board
void displayBoard() {
    int i, j;

    printf("\n  1 2 3 4 5 6 7 8\n");

    for (i = 0; i < SIZE; i++) {
        printf("%d ", i + 1);

        for (j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }

        printf("\n");
    }
}

// Check whether a move is valid
int isValidMove(int row, int col, char player) {
    int d, r, c;
    char opponent;
    if (row < 0 || row >= SIZE || col < 0 || col >= SIZE)
        return 0;
    if (board[row][col] != '.')
        return 0;
    opponent = (player == 'B') ? 'W' : 'B';
    for (d = 0; d < 8; d++) {
        r = row + dr[d];
        c = col + dc[d];
        if (r >= 0 && r < SIZE && c >= 0 && c < SIZE
            && board[r][c] == opponent) {
            r += dr[d];
            c += dc[d];
            while (r >= 0 && r < SIZE && c >= 0 && c < SIZE) {
                if (board[r][c] == player)
                    return 1;
                if (board[r][c] == '.')
                    break;
                r += dr[d];
                c += dc[d];
            }
        }
    }

    return 0;
}

// Place a disc and flip opponent discs
void makeMove(int row, int col, char player) {
    int d, r, c, startR, startC;
    char opponent;

    opponent = (player == 'B') ? 'W' : 'B';

    board[row][col] = player;

    for (d = 0; d < 8; d++) {
        r = row + dr[d];
        c = col + dc[d];

        if (r >= 0 && r < SIZE && c >= 0 && c < SIZE
            && board[r][c] == opponent) {

            startR = r;
            startC = c;

            r += dr[d];
            c += dc[d];

            while (r >= 0 && r < SIZE && c >= 0 && c < SIZE) {
                if (board[r][c] == player) {
                    while (startR != r || startC != c) {
                        board[startR][startC] = player;
                        startR += dr[d];
                        startC += dc[d];
                    }
                    break;
                }

                if (board[r][c] == '.')
                    break;

                r += dr[d];
                c += dc[d];
            }
        }
    }
}
// Check whether a player has any valid move
int hasValidMove(char player) {
    int i, j;

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (isValidMove(i, j, player))
                return 1;
        }
    }

    return 0;
}

// Count the discs of each player
void calculateScore(int *black, int *white) {
    int i, j;

    *black = 0;
    *white = 0;

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j] == 'B')
                (*black)++;

            else if (board[i][j] == 'W')
                (*white)++;
        }
    }
}

// Main game
int main() {
    char player = 'B';
    int row, col;
    int black, white;
    int passes = 0;

    initializeBoard();

    printf("Welcome to Othello!\n");
    printf("Player B: Black\n");
    printf("Player W: White\n");
    printf("Enter row and column between 1 and 8.\n");

    while (passes < 2) {
        displayBoard();

        if (!hasValidMove(player)) {
            printf("\nPlayer %c has no valid moves. Turn skipped.\n", player);
            passes++;

            player = (player == 'B') ? 'W' : 'B';
            continue;
        }

        passes = 0;

        printf("\nPlayer %c's turn.\n", player);
        printf("Enter row and column: ");

        if (scanf("%d %d", &row, &col) != 2) {
            printf("Invalid input. Please enter numbers.\n");

            while (getchar() != '\n');
            continue;
        }

        row--;
        col--;

        if (!isValidMove(row, col, player)) {
            printf("Invalid move! Try again.\n");
            continue;
        }

        makeMove(row, col, player);

        player = (player == 'B') ? 'W' : 'B';
    }

    displayBoard();

    calculateScore(&black, &white);

    printf("\n========== GAME OVER ==========\n");
    printf("Black score: %d\n", black);
    printf("White score: %d\n", white);

    if (black > white)
        printf("Black wins!\n");

    else if (white > black)
        printf("White wins!\n");

    else
        printf("It's a draw!\n");

    return 0;
}
