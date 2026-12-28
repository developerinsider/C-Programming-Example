/*******************************************************
 Statement - Let green letters rain over the screen
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <graphics.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>
#include <dos.h>

#define COLUMNS 64
#define ROWS 48
#define CELL 10

int head[COLUMNS];          /* row of the first letter */
int length[COLUMNS];        /* letters in this column */
int speed[COLUMNS];         /* 1 is fast, 3 is slow */

void startColumn(int column);
void drawLetter(int column, int row, int color);
void eraseLetter(int column, int row);

int main(void)
{
    int driver = DETECT, mode;
    int i, round = 0;

    initgraph(&driver, &mode, "C:\\TURBOC3\\BGI");
    if (graphresult() != grOk)
    {
        printf("Graphics mode could not be started.\n");
        getch();
        return 1;
    }
    randomize();
    for (i = 0; i < COLUMNS; i++)
        startColumn(i);

    while (!kbhit())
    {
        round++;
        for (i = 0; i < COLUMNS; i++)
        {
            if (round % speed[i] != 0)
                continue;

            /* The first letter is white. The ones behind it
               get darker, and the last one disappears. */
            head[i]++;
            drawLetter(i, head[i], WHITE);
            drawLetter(i, head[i] - 1, LIGHTGREEN);
            drawLetter(i, head[i] - length[i] / 2, GREEN);
            eraseLetter(i, head[i] - length[i]);
            if (head[i] - length[i] > ROWS)
                startColumn(i);
        }
        delay(30);
    }

    getch();
    closegraph();
    return 0;
}

/* The rain begins above the screen, at another time in
   every column */
void startColumn(int column)
{
    head[column] = -random(ROWS);
    length[column] = 10 + random(25);
    speed[column] = 1 + random(3);
}

/* Every time, another letter appears in the same place */
void drawLetter(int column, int row, int color)
{
    char letter[2] = " ";

    if (row < 0 || row >= ROWS)
        return;
    eraseLetter(column, row);
    letter[0] = '!' + random(94);
    setcolor(color);
    outtextxy(column * CELL + 1, row * CELL + 1, letter);
}

void eraseLetter(int column, int row)
{
    int x = column * CELL, y = row * CELL;

    if (row < 0 || row >= ROWS)
        return;
    setfillstyle(SOLID_FILL, BLACK);
    bar(x, y, x + CELL - 1, y + CELL - 1);
}
