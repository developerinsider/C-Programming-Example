/*******************************************************
 Statement - Falling blocks: a game like Tetris
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <graphics.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>
#include <dos.h>

#define CELL 20
#define COLUMNS 10
#define ROWS 20
#define EDGE_X 220
#define EDGE_Y 40

#define UP 72
#define DOWN 80
#define LEFT 75
#define RIGHT 77
#define ESCAPE 27

/* Seven shapes. Each has four cells around the cell 0, 0 */
int shape[7][4][2] =
{
    {{-1, 0}, {0, 0}, {1, 0}, {2, 0}},
    {{0, 0}, {1, 0}, {0, 1}, {1, 1}},
    {{-1, 0}, {0, 0}, {1, 0}, {0, 1}},
    {{-1, 0}, {0, 0}, {1, 0}, {1, 1}},
    {{-1, 0}, {0, 0}, {1, 0}, {-1, 1}},
    {{0, 0}, {1, 0}, {-1, 1}, {0, 1}},
    {{-1, 0}, {0, 0}, {0, 1}, {1, 1}}
};
int color[7] = {LIGHTCYAN, YELLOW, LIGHTMAGENTA, LIGHTBLUE,
                BROWN, LIGHTGREEN, LIGHTRED};

int field[ROWS][COLUMNS];    /* 0 is empty, or a color */
int part[4][2];              /* the shape that is falling */
int kind, nextKind, x, y, lines = 0;

int fits(int newX, int newY, int cells[4][2]);
void drawCell(int column, int row, int cellColor);
void drawShape(int cellColor);
int newShape(void);
void moveTo(int newX, int newY);
void rotate(void);
int fall(void);
void removeLines(void);
void showText(void);

int main(void)
{
    int driver = VGA, mode = VGAHI;
    int key = 0, count = 0, pause, playing;

    initgraph(&driver, &mode, "C:\\TURBOC3\\BGI");
    if (graphresult() != grOk)
    {
        printf("Graphics mode could not be started.\n");
        getch();
        return 1;
    }
    randomize();
    rectangle(EDGE_X - 2, EDGE_Y - 2, EDGE_X + COLUMNS * CELL + 1,
              EDGE_Y + ROWS * CELL + 1);
    outtextxy(20, 60, "Left, right: move");
    outtextxy(20, 80, "Up: turn");
    outtextxy(20, 100, "Down: faster");
    outtextxy(20, 120, "Space: drop");
    outtextxy(20, 140, "Esc: end");
    nextKind = random(7);
    playing = newShape();

    while (playing && key != ESCAPE)
    {
        delay(25);
        key = kbhit() ? getch() : 1;
        if (key == ' ')
            while (fits(x, y + 1, part))
                moveTo(x, y + 1);
        if (key == 0)    /* an arrow key sends a second code */
        {
            key = getch();
            if (key == LEFT && fits(x - 1, y, part))
                moveTo(x - 1, y);
            else if (key == RIGHT && fits(x + 1, y, part))
                moveTo(x + 1, y);
            else if (key == UP)
                rotate();
            else if (key == DOWN)
                count = 100;
        }

        /* One row down every half second, later faster */
        pause = 20 - lines / 5;
        if (++count >= (pause > 4 ? pause : 4))
        {
            count = 0;
            playing = fall();
        }
    }

    outtextxy(EDGE_X + 230, 300, "Game over");
    getch();
    closegraph();
    return 0;
}

/* Are all four cells inside the field and free? */
int fits(int newX, int newY, int cells[4][2])
{
    int i, column, row;

    for (i = 0; i < 4; i++)
    {
        column = newX + cells[i][0];
        row = newY + cells[i][1];
        if (column < 0 || column >= COLUMNS || row >= ROWS)
            return 0;
        if (row >= 0 && field[row][column] != 0)
            return 0;
    }
    return 1;
}

void drawCell(int column, int row, int cellColor)
{
    int left = EDGE_X + column * CELL, top = EDGE_Y + row * CELL;

    setfillstyle(SOLID_FILL, cellColor);
    if (row >= 0)
        bar(left, top, left + CELL - 2, top + CELL - 2);
}

void drawShape(int cellColor)
{
    int i;
    for (i = 0; i < 4; i++)
        drawCell(x + part[i][0], y + part[i][1], cellColor);
}

/* Returns 0 if there is no room for the new shape */
int newShape(void)
{
    int i;

    kind = nextKind;
    nextKind = random(7);
    for (i = 0; i < 4; i++)
    {
        part[i][0] = shape[kind][i][0];
        part[i][1] = shape[kind][i][1];
    }
    x = 4;
    y = 0;
    showText();
    drawShape(color[kind]);
    return fits(x, y, part);
}

void moveTo(int newX, int newY)
{
    drawShape(BLACK);
    x = newX;
    y = newY;
    drawShape(color[kind]);
}

/* A quarter turn: column, row becomes -row, column */
void rotate(void)
{
    int turned[4][2], i;

    for (i = 0; i < 4; i++)
    {
        turned[i][0] = -part[i][1];
        turned[i][1] = part[i][0];
    }
    if (kind == 1 || !fits(x, y, turned))    /* 1 is the square */
        return;

    drawShape(BLACK);
    for (i = 0; i < 4; i++)
    {
        part[i][0] = turned[i][0];
        part[i][1] = turned[i][1];
    }
    drawShape(color[kind]);
}

/* One row down. If that is not possible, the shape stays. */
int fall(void)
{
    int i, row;

    if (fits(x, y + 1, part))
    {
        moveTo(x, y + 1);
        return 1;
    }
    for (i = 0; i < 4; i++)
    {
        row = y + part[i][1];
        if (row < 0)
            return 0;        /* the field is full */
        field[row][x + part[i][0]] = color[kind];
    }
    removeLines();
    return newShape();
}

/* Everything above a full row moves down by one */
void removeLines(void)
{
    int row, column, above, filled;

    for (row = 0; row < ROWS; row++)
    {
        filled = 0;
        for (column = 0; column < COLUMNS; column++)
            filled = filled + (field[row][column] != 0);
        if (filled < COLUMNS)
            continue;

        lines++;
        for (above = row; above >= 0; above--)
        {
            for (column = 0; column < COLUMNS; column++)
            {
                field[above][column] =
                    above > 0 ? field[above - 1][column] : 0;
                drawCell(column, above, field[above][column]);
            }
        }
    }
}

void showText(void)
{
    int i, left, top;
    char text[20];

    setfillstyle(SOLID_FILL, BLACK);
    bar(460, 50, 639, 170);
    sprintf(text, "Lines: %d", lines);
    outtextxy(460, 60, text);
    outtextxy(460, 90, "Next:");
    setfillstyle(SOLID_FILL, color[nextKind]);
    for (i = 0; i < 4; i++)
    {
        left = 500 + shape[nextKind][i][0] * CELL;
        top = 115 + shape[nextKind][i][1] * CELL;
        bar(left, top, left + CELL - 2, top + CELL - 2);
    }
}
