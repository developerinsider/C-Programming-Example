/*******************************************************
 Statement - Solve a Sudoku with backtracking and watch it
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <graphics.h>
#include <stdio.h>
#include <conio.h>
#include <dos.h>

#define CELL 46
#define EDGE_X 30
#define EDGE_Y 34

/* 0 is an empty cell */
int grid[9][9] =
{
    {5, 0, 4, 0, 0, 8, 0, 0, 2},
    {6, 0, 2, 0, 0, 0, 3, 0, 8},
    {0, 0, 0, 3, 0, 2, 5, 0, 7},
    {8, 0, 0, 7, 0, 1, 0, 2, 0},
    {0, 0, 6, 0, 0, 0, 7, 0, 0},
    {0, 1, 0, 9, 0, 4, 0, 0, 6},
    {9, 0, 1, 5, 0, 7, 0, 0, 0},
    {2, 0, 7, 0, 0, 0, 6, 0, 5},
    {3, 0, 0, 2, 0, 0, 1, 0, 9}
};
int tries = 0;

void drawGrid(void);
void drawNumber(int row, int column, int color);
int fits(int row, int column, int number);
int solve(int cell);
void showTries(char *text);

int main(void)
{
    int driver = VGA, mode = VGAHI;

    initgraph(&driver, &mode, "C:\\TURBOC3\\BGI");
    if (graphresult() != grOk)
    {
        printf("Graphics mode could not be started.\n");
        getch();
        return 1;
    }

    drawGrid();
    delay(1000);
    showTries(solve(0) ? "Solved!" : "No solution.");

    getch();
    closegraph();
    return 0;
}

/* Fills this cell and all cells after it.
   Cell 0 is at the top left, cell 80 at the bottom right. */
int solve(int cell)
{
    int row = cell / 9, column = cell % 9, number;

    if (cell == 81)
        return 1;                   /* nothing left to do */
    if (grid[row][column] != 0)
        return solve(cell + 1);     /* this number was given */

    for (number = 1; number <= 9; number++)
    {
        if (!fits(row, column, number))
            continue;
        tries++;
        grid[row][column] = number;
        drawNumber(row, column, YELLOW);
        showTries("");
        delay(20);
        if (solve(cell + 1))
            return 1;
    }

    /* No number works, so an earlier one must be wrong */
    grid[row][column] = 0;
    drawNumber(row, column, YELLOW);
    return 0;
}

/* Is the number free in the row, the column and the block? */
int fits(int row, int column, int number)
{
    int i;

    for (i = 0; i < 9; i++)
    {
        if (grid[row][i] == number || grid[i][column] == number)
            return 0;
        if (grid[row / 3 * 3 + i / 3][column / 3 * 3 + i % 3]
            == number)
            return 0;
    }
    return 1;
}

void drawGrid(void)
{
    int i, k;

    for (i = 0; i <= 9; i++)
    {
        /* Every third line is thick */
        setlinestyle(SOLID_LINE, 0,
                     i % 3 ? NORM_WIDTH : THICK_WIDTH);
        setcolor(i % 3 ? DARKGRAY : WHITE);
        line(EDGE_X + i * CELL, EDGE_Y, EDGE_X + i * CELL,
             EDGE_Y + 9 * CELL);
        line(EDGE_X, EDGE_Y + i * CELL, EDGE_X + 9 * CELL,
             EDGE_Y + i * CELL);
    }
    for (i = 0; i < 9; i++)
        for (k = 0; k < 9; k++)
            if (grid[i][k] != 0)
                drawNumber(i, k, WHITE);
}

void drawNumber(int row, int column, int color)
{
    int x = EDGE_X + column * CELL, y = EDGE_Y + row * CELL;
    char text[2];

    setfillstyle(SOLID_FILL, BLACK);
    bar(x + 8, y + 8, x + CELL - 8, y + CELL - 8);
    if (grid[row][column] == 0)
        return;
    sprintf(text, "%d", grid[row][column]);
    setcolor(color);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 3);
    outtextxy(x + 13, y + 12, text);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
}

void showTries(char *text)
{
    char number[20];

    sprintf(number, "%d", tries);
    setcolor(WHITE);
    outtextxy(480, 60, "Numbers tried:");
    setfillstyle(SOLID_FILL, BLACK);
    bar(480, 80, 600, 130);
    outtextxy(480, 80, number);
    outtextxy(480, 110, text);
}
