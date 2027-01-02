/*******************************************************
 Statement - Conway's Game of Life with a glider gun
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <graphics.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>
#include <dos.h>

#define CELL 10
#define COLUMNS 62
#define ROWS 42
#define TOP 40
#define ESCAPE 27

/* One row and column more on each side, so that every cell
   has eight neighbors. The edge always stays empty. */
char now[ROWS + 2][COLUMNS + 2], later[ROWS + 2][COLUMNS + 2];
int generation;

/* This figure sends a new glider every 30 generations */
char *gun[9] =
{
    "........................O...........",
    "......................O.O...........",
    "............OO......OO............OO",
    "...........O...O....OO............OO",
    "OO........O.....O...OO..............",
    "OO........O...O.OO....O.O...........",
    "..........O.....O.......O...........",
    "...........O...O....................",
    "............OO......................"
};

void start(int random_cells);
void drawCell(int row, int column);
void step(void);

int main(void)
{
    int driver = DETECT, mode;
    int key = 0;

    initgraph(&driver, &mode, "C:\\TURBOC3\\BGI");
    if (graphresult() != grOk)
    {
        printf("Graphics mode could not be started.\n");
        getch();
        return 1;
    }
    randomize();
    start(0);

    while (key != ESCAPE)
    {
        delay(40);
        step();
        key = kbhit() ? getch() : 0;
        if (key == 'g' || key == 'r')
            start(key == 'r');
    }

    closegraph();
    return 0;
}

/* The glider gun, or a field full of random cells */
void start(int random_cells)
{
    int row, column, alive;

    cleardevice();
    outtextxy(10, 10, "G: glider gun    R: random    Esc: end");
    for (row = 0; row < ROWS + 2; row++)
    {
        for (column = 0; column < COLUMNS + 2; column++)
        {
            alive = 0;
            if (row > 0 && row <= ROWS &&
                column > 0 && column <= COLUMNS)
            {
                if (random_cells)
                    alive = random(4) == 0;
                else if (row > 2 && row < 12 &&
                         column > 2 && column < 39)
                    alive = gun[row - 3][column - 3] == 'O';
            }
            now[row][column] = later[row][column] = alive;
            if (alive)
                drawCell(row, column);
        }
    }
    generation = 0;
}

void drawCell(int row, int column)
{
    int x = column * CELL, y = TOP + (row - 1) * CELL;

    setfillstyle(SOLID_FILL, now[row][column] ? YELLOW : BLACK);
    bar(x, y, x + CELL - 2, y + CELL - 2);
}

/* Calculates the next generation and draws what has changed */
void step(void)
{
    int row, column, around, i;
    char text[30];

    for (row = 1; row <= ROWS; row++)
    {
        for (column = 1; column <= COLUMNS; column++)
        {
            around = -now[row][column];
            for (i = -1; i <= 1; i++)
                around = around + now[row + i][column - 1] +
                         now[row + i][column] +
                         now[row + i][column + 1];
            later[row][column] = around == 3 ||
                                 (around == 2 && now[row][column]);
        }
    }

    for (row = 1; row <= ROWS; row++)
    {
        for (column = 1; column <= COLUMNS; column++)
        {
            if (now[row][column] != later[row][column])
            {
                now[row][column] = later[row][column];
                drawCell(row, column);
            }
        }
    }

    generation++;
    sprintf(text, "Generation %d  ", generation);
    setfillstyle(SOLID_FILL, BLACK);
    bar(480, 8, 639, 20);
    outtextxy(480, 10, text);
}
