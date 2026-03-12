#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>
#include <conio.h>

// ─── Board Configuration ────────────────────────────────────────────────────
#define SIZE          5   // Board is SIZE x SIZE
#define WIN_CONDITION 4   // Need 4 in a row to win on a 5x5 board

char board[SIZE][SIZE];
const char PLAYER   = 'X';
const char COMPUTER = 'O';

// ─── Function Declarations ──────────────────────────────────────────────────
void resetBoard();
void printBoard();
int  checkFreeSpaces();
void playerMove();
void computerMove();
char checkWinner();
void printWinner(char);

// ─── Main ───────────────────────────────────────────────────────────────────
int main()
{
    srand(time(0));

    char a;
    printf("Project By: Reymel M. Dela Cruz & Josh Deus\n\n");
    printf("  !!!!Welcome To Tic Tac Toe Game!!!!\n\n");
    printf("\n  (Press Any Key To Continue...)     \n");
    getch();
    system("cls");

    printf("Game Instructions:\n");
    printf("\n-> The game is played on a grid that's 5 squares by 5 squares.\n");
    printf("You are X, the computer is O. Players take turns putting their marks in empty squares.");
    printf("\n\n-> The first player to get 4 of their marks in a row (up, down, across, or diagonally) is the winner.");
    printf("\n\n-> When all 25 squares are full with no winner, the game ends in a tie.");
    printf("\n\n-> Enter the row and column number (1-5) to place your mark.");
    printf("\n\n-> If You Want To Exit Press ESC.\n");
    printf("\n\n\nPress Any Key To Play The Game...\n");
    a = getch();

    char winner   = ' ';
    char response = ' ';

    do
    {
        winner   = ' ';
        response = ' ';
        resetBoard();
        system("cls"); // Clear screen at the start of every new game (including restarts)

        while (winner == ' ' && checkFreeSpaces() != 0)
        {
            system("cls");
            printBoard();

            playerMove();
            winner = checkWinner();
            if (winner != ' ' || checkFreeSpaces() == 0) break;

            system("cls");
            computerMove();
            winner = checkWinner();
            if (winner != ' ' || checkFreeSpaces() == 0) break;
        }

        system("cls");
        printBoard();
        printWinner(winner);

        printf("\nWould you like to play again? (Y/N): ");
        scanf(" %c", &response);
        response = toupper(response);

        // If restarting, show a brief message before clearing
        if (response == 'Y')
        {
            printf("\nStarting new game...\n");
            // Small pause so the player sees the message
            for(volatile long i = 0; i < 200000000L; i++);
        }

    } while (response == 'Y');

    system("cls");
    printf("Thanks for playing!\n");
    return 0;
}

// ─── Reset Board ────────────────────────────────────────────────────────────
void resetBoard()
{
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            board[i][j] = ' ';
}

// ─── Print Board ────────────────────────────────────────────────────────────
void printBoard()
{
    printf("\n    ");
    for (int j = 0; j < SIZE; j++)
        printf("  %d  ", j + 1);
    printf("\n    ");
    for (int j = 0; j < SIZE; j++)
        printf("-----");
    printf("\n");

    for (int i = 0; i < SIZE; i++)
    {
        printf(" %d |", i + 1);
        for (int j = 0; j < SIZE; j++)
        {
            printf("  %c  ", board[i][j]);
            if (j < SIZE - 1) printf("|");
        }
        printf("\n");

        if (i < SIZE - 1)
        {
            printf("   |");
            for (int j = 0; j < SIZE; j++)
            {
                printf("-----");
                if (j < SIZE - 1) printf("+");
            }
            printf("\n");
        }
    }
    printf("\n");
}

// ─── Check Free Spaces ──────────────────────────────────────────────────────
int checkFreeSpaces()
{
    int freeSpaces = SIZE * SIZE;
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (board[i][j] != ' ')
                freeSpaces--;
    return freeSpaces;
}

// ─── Player Move ────────────────────────────────────────────────────────────
void playerMove()
{
    int x, y;

    do
    {
        printf("Enter row #(1-%d): ", SIZE);
        scanf("%d", &x);
        printf("Enter column #(1-%d): ", SIZE);
        scanf("%d", &y);

        if (x < 1 || x > SIZE || y < 1 || y > SIZE)
        {
            printf("Out of range! Please enter a number between 1 and %d.\n", SIZE);
            continue;
        }

        if (board[x - 1][y - 1] != ' ')
        {
            printf("Invalid move! That space is already taken.\n");
        }
        else
        {
            board[x - 1][y - 1] = PLAYER;
            break;
        }

    } while (1);
}

// ─── Computer Move ──────────────────────────────────────────────────────────
void computerMove()
{
    int x, y;

    if (checkFreeSpaces() > 0)
    {
        do
        {
            x = rand() % SIZE;
            y = rand() % SIZE;
        } while (board[x][y] != ' ');

        board[x][y] = COMPUTER;
    }
    else
    {
        printWinner(' ');
    }
}

// ─── Check Winner ───────────────────────────────────────────────────────────
char checkWinner()
{
    // Check rows
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j <= SIZE - WIN_CONDITION; j++)
        {
            char c = board[i][j];
            if (c == ' ') continue;
            int win = 1;
            for (int k = 1; k < WIN_CONDITION; k++)
                if (board[i][j + k] != c) { win = 0; break; }
            if (win) return c;
        }
    }

    // Check columns
    for (int i = 0; i <= SIZE - WIN_CONDITION; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            char c = board[i][j];
            if (c == ' ') continue;
            int win = 1;
            for (int k = 1; k < WIN_CONDITION; k++)
                if (board[i + k][j] != c) { win = 0; break; }
            if (win) return c;
        }
    }

    // Check diagonal: top-left → bottom-right
    for (int i = 0; i <= SIZE - WIN_CONDITION; i++)
    {
        for (int j = 0; j <= SIZE - WIN_CONDITION; j++)
        {
            char c = board[i][j];
            if (c == ' ') continue;
            int win = 1;
            for (int k = 1; k < WIN_CONDITION; k++)
                if (board[i + k][j + k] != c) { win = 0; break; }
            if (win) return c;
        }
    }

    // Check diagonal: top-right → bottom-left
    for (int i = 0; i <= SIZE - WIN_CONDITION; i++)
    {
        for (int j = WIN_CONDITION - 1; j < SIZE; j++)
        {
            char c = board[i][j];
            if (c == ' ') continue;
            int win = 1;
            for (int k = 1; k < WIN_CONDITION; k++)
                if (board[i + k][j - k] != c) { win = 0; break; }
            if (win) return c;
        }
    }

    return ' ';
}

// ─── Print Winner ───────────────────────────────────────────────────────────
void printWinner(char winner)
{
    if      (winner == PLAYER)   printf("\nYOU WIN!\n");
    else if (winner == COMPUTER) printf("\nYOU LOSE!\n");
    else                         printf("\nIT'S A TIE!\n");
}
