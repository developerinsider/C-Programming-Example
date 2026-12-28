/*******************************************************
 Statement - Draw a line with Bresenham's algorithm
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

void bresenham(int x1, int y1, int x2, int y2);
void plot(int x, int y);
void showStep(int row, int p, int x, int y);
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
    bresenham(x1, y1, x2, y2);

    /* The exact line, to compare */
    setcolor(LIGHTRED);
    line(x1 * CELL + 7, y1 * CELL + 7,
         x2 * CELL + 7, y2 * CELL + 7);

    getch();
    closegraph();
    return 0;
}

void bresenham(int x1, int y1, int x2, int y2)
{
    int dx = abs(x2 - x1), dy = abs(y2 - y1);
    int stepX = x1 < x2 ? 1 : -1;
    int stepY = y1 < y2 ? 1 : -1;
    int steep = dy > dx;
    int x = x1, y = y1, p, i, old;

    /* A steep line goes along y. Then both sides change roles */
    if (steep)
    {
        old = dx;
        dx = dy;
        dy = old;
    }

    p = 2 * dy - dx;
    for (i = 0; i <= dx; i++)
    {
        plot(x, y);
        showStep(i, p, x, y);

        /* p says whether the line is closer to the next row */
        if (p >= 0)
        {
            if (steep)
                x += stepX;
            else
                y += stepY;
            p -= 2 * dx;
        }

        if (steep)
            y += stepY;
        else
            x += stepX;
        p += 2 * dy;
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

/* The table on the right */
void showStep(int row, int p, int x, int y)
{
    char text[40];

    sprintf(text, "%4d   %2d %2d", p, x, y);
    outtextxy(480, 26 + row * 14, text);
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
    outtextxy(480, 6, "   p    x  y");
    setcolor(WHITE);
}
