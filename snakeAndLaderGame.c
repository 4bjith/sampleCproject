#include <stdio.h>
#include <stdlib.h>
#include <time.h>
// #include<ncurses.h>

int rollDie() { return rand() % 6 + 1; }

int player1, player2;

void printBoard()
{
    int board[101];
    for (int i = 0; i <= 100; i++)
    {
        board[i] = i;
    }
    int alt = 0;
    int iterLR = 101;
    int iterRL = 80;
    int val = 100;
    while (val--)
    {
        if (alt == 0)
        {
            iterLR--;

            if (iterLR == player1)
            {
                printf("#P1   ");
            }
            else if (iterLR == player2)
            {
                printf("#P2   ");
            }
            else
            {
                printf("%d   ", board[iterLR]);
            }
            if (iterLR % 10 == 1)
            {
                printf("\n\n");
                alt = 1;
                iterLR -= 10;
            }
        }
        else
        {
            iterRL++;

            if (iterRL == player1)
            {
                printf("#P1   ");
            }
            else if (iterRL == player2)
            {
                printf("#P2   ");
            }
            else
            {
                printf("%d   ", board[iterRL]);
            }
            if (iterRL % 10 == 0)
            {
                printf("\n\n");
                alt = 0;
                iterRL -= 30;
            }
        }
        if (iterRL == 10)

        {
            break;
        }
    }
    printf("\n");
}
int movePlayer(int currentPlayer, int roll)
{
    int newPosition = currentPlayer + roll;

    int snakeAndlader[101];
    for (int i = 0; i <= 100; i++)
    {
        snakeAndlader[i] = 0;
    }
    snakeAndlader[6] = 40;
    snakeAndlader[23] = -10;
    snakeAndlader[45] = -7;
    snakeAndlader[61] = -18;
    snakeAndlader[65] = -8;
    snakeAndlader[77] = 10;
    snakeAndlader[97] = -20;

    int newSquare = newPosition + snakeAndlader[newPosition];

    if (newSquare > 100)
    {
        return currentPlayer;
    }
    return newSquare;
}
// Main function fo the code;

int main()
{
    srand(time(0));
    int currentPlayer = 1;
    int won = 0;

    printf("Snake And Ladder Game\n");

    while (!won)
    {
        printf("\nplayer %d, Press enter for roll the die...", currentPlayer);
        getchar();
        int roll = rollDie();
        printf("You rolled a %d\n", roll);

        if (currentPlayer == 1)
        {
            player1 = movePlayer(player1, roll);
            printf("Player 1 is at squre %d\n\n", player1);
            printBoard();
            if (player1 == 100)
            {
                printf("Player 1 Wins! \n");
                won = 1;
            }
        }
        else
        {
            player2 = movePlayer(player2, roll);
            printf("Player 2 is at squre %d\n\n", player2);
            printBoard();
            if (player2 == 100)
            {
                printf("Player 2 Won! \n");
                won = 1;
            }
        }
        currentPlayer = (currentPlayer == 1) ? 2 : 1;
    }
    return 0;
}
