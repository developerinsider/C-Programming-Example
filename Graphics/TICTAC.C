/*******************************************************
 Statement - Tic tac toe against a computer that never loses
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <graphics.h>
#include <stdio.h>
#include <conio.h>
#include <dos.h>

#define SIZE 120
#define EDGE_X 140
#define EDGE_Y 70
#define ESCAPE 27
#define ENTER 13

/* ' ' is free, X is the player, O is the computer */
char board[9];

/* The eight lines that win */
int line3[8][3] =
{
    {0, 1, 2}, {3, 4, 5}, {6, 7, 8}, {0, 3, 6},
    {1, 4, 7}, {2, 5, 8}, {0, 4, 8}, {2, 4, 6}
};

void drawBoard(void);
void play(int place, char who);
char winner(void);
int value(char who, int *place);
int askPlace(void);
void say(char *text);

int main(void)
{
    int driver = VGA, mode = VGAHI;
    int i, place = 0;

    initgraph(&driver, &mode, "C:\\TURBOC3\\BGI");
    if (graphresult() != grOk)
    {
        printf("Graphics mode could not be started.\n");
        getch();
        return 1;
    }

    do
    {
        for (i = 0; i < 9; i++)
            board[i] = ' ';
        drawBoard();

        while (winner() == ' ')
        {
            say("Your turn: press a number from 1 to 9");
            place = askPlace();
            if (place < 0)
                break;
            play(place, 'X');
            delay(400);
            if (winner() == ' ')
            {
                value('O', &place);
                play(place, 'O');
                delay(400);
            }
        }
        if (place >= 0)
        {
            say(winner() == 'O' ?
                "The computer wins. Enter: again  Esc: end" :
                "A draw. Enter: again  Esc: end");
            delay(400);
            while ((place = getch()) != ENTER && place != ESCAPE)
                ;
        }
    } while (place == ENTER);

    closegraph();
    return 0;
}

/* Waits for the number of a free place. -1 means Esc */
int askPlace(void)
{
    int key;

    while ((key = getch()) != ESCAPE)
        if (key >= '1' && key <= '9' && board[key - '1'] == ' ')
            return key - '1';
    return -1;
}

/* X, O, - for a draw, or a space while the game goes on */
char winner(void)
{
    int i;

    for (i = 0; i < 8; i++)
        if (board[line3[i][0]] != ' ' &&
            board[line3[i][0]] == board[line3[i][1]] &&
            board[line3[i][0]] == board[line3[i][2]])
            return board[line3[i][0]];
    for (i = 0; i < 9; i++)
        if (board[i] == ' ')
            return ' ';
    return '-';
}

/* Tries every move to the end of the game. 1 means that the
   computer wins, -1 that it loses, and 0 is a draw. */
int value(char who, int *place)
{
    int i, result, best = who == 'O' ? -2 : 2, next;
    char end = winner();

    if (end != ' ')
        return end == 'O' ? 1 : end == 'X' ? -1 : 0;
    for (i = 0; i < 9; i++)
    {
        if (board[i] != ' ')
            continue;
        board[i] = who;
        result = value(who == 'O' ? 'X' : 'O', &next);
        board[i] = ' ';
        if (who == 'O' ? result > best : result < best)
        {
            best = result;
            *place = i;
        }
    }
    return best;
}

void drawBoard(void)
{
    int i;
    char text[2];

    cleardevice();
    setcolor(LIGHTGRAY);
    setlinestyle(SOLID_LINE, 0, THICK_WIDTH);
    for (i = 1; i < 3; i++)
    {
        line(EDGE_X + i * SIZE, EDGE_Y, EDGE_X + i * SIZE,
             EDGE_Y + 3 * SIZE);
        line(EDGE_X, EDGE_Y + i * SIZE, EDGE_X + 3 * SIZE,
             EDGE_Y + i * SIZE);
    }
    setcolor(DARKGRAY);
    for (i = 0; i < 9; i++)
    {
        sprintf(text, "%d", i + 1);
        outtextxy(EDGE_X + i % 3 * SIZE + 10,
                  EDGE_Y + i / 3 * SIZE + 10, text);
    }
}

void play(int place, char who)
{
    int x = EDGE_X + place % 3 * SIZE + SIZE / 2;
    int y = EDGE_Y + place / 3 * SIZE + SIZE / 2;

    board[place] = who;
    setcolor(who == 'X' ? YELLOW : LIGHTCYAN);
    setlinestyle(SOLID_LINE, 0, THICK_WIDTH);
    if (who == 'X')
    {
        line(x - 32, y - 32, x + 32, y + 32);
        line(x - 32, y + 32, x + 32, y - 32);
    }
    else
        circle(x, y, 36);
}

void say(char *text)
{
    setfillstyle(SOLID_FILL, BLACK);
    bar(0, 20, 639, 50);
    setcolor(WHITE);
    outtextxy(EDGE_X, 30, text);
}
