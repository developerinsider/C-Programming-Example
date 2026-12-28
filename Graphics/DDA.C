/*******************************************************
 Statement - Draw a line with the DDA algorithm
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <graphics.h>
#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <dos.h>

#define CELL 15
#define MAX 29

void dda(int x1, int y1, int x2, int y2);
void plot(int x, int y);
void showStep(int row, float x, float y);
void drawGrid(void);

int main(void)
{
    int driver = VGA, mode = VGAHI;
    int x1, y1, x2, y2;
    clrscr();

    printf("Start of the line, x and y (0 to %d): ", MAX);
    scanf("%d %d", &x1, &y1);
    printf("End of the line, x and y (0 to %d): ", MAX);
    scanf("%d %d", &x2, &y2);

    if (x1 < 0 || y1 < 0 || x2 < 0 || y2 < 0
        || x1 > MAX || y1 > MAX || x2 > MAX || y2 > MAX)
    {
        printf("Please enter only numbers from 0 to %d.\n", MAX);
        getch();
        return 1;
    }

    initgraph(&driver, &mode, "C:\\TURBOC3\\BGI");
    if (graphresult() != grOk)
    {
        printf("Graphics mode could not be started.\n");
        getch();
        return 1;
    }

    drawGrid();
    dda(x1, y1, x2, y2);

    /* The exact line, to compare */
    setcolor(LIGHTRED);
    line(x1 * CELL + 7, y1 * CELL + 7,
         x2 * CELL + 7, y2 * CELL + 7);

    getch();
    closegraph();
    return 0;
}

void dda(int x1, int y1, int x2, int y2)
{
    int i, steps;
    float x = x1, y = y1, stepX, stepY;

    /* The longer side says how many steps we need */
    steps = abs(x2 - x1);
    if (abs(y2 - y1) > steps)
        steps = abs(y2 - y1);

    /* Start and end are the same point */
    if (steps == 0)
    {
        plot(x1, y1);
        return;
    }

    stepX = (float) (x2 - x1) / steps;
    stepY = (float) (y2 - y1) / steps;

    for (i = 0; i <= steps; i++)
    {
        /* + 0.5 rounds to the nearest whole number */
        plot((int) (x + 0.5), (int) (y + 0.5));
        showStep(i, x, y);
        x += stepX;
        y += stepY;
        delay(150);
    }
}

/* One large square for each point, so that you can see it.
   For a normal line, use putpixel(x, y, YELLOW); */
void plot(int x, int y)
{
    setfillstyle(SOLID_FILL, YELLOW);
    bar(x * CELL + 2, y * CELL + 2, x * CELL + 13, y * CELL + 13);
}

/* The table on the right: the exact values and the point */
void showStep(int row, float x, float y)
{
    char text[40];

    sprintf(text, "%5.2f %5.2f   %2d %2d", x, y,
            (int) (x + 0.5), (int) (y + 0.5));
    outtextxy(470, 26 + row * 14, text);
}

void drawGrid(void)
{
    int i;

    setcolor(DARKGRAY);
    for (i = 0; i <= MAX + 1; i++)
    {
        line(i * CELL, 0, i * CELL, 450);
        line(0, i * CELL, 450, i * CELL);
    }
    setcolor(LIGHTGREEN);
    outtextxy(470, 6, "    x     y   point");
    setcolor(WHITE);
}
