/*******************************************************
 Statement - Draw a circle with the midpoint algorithm
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <graphics.h>
#include <stdio.h>
#include <conio.h>
#include <dos.h>

#define CELL 15
#define MIDDLE 15
#define MAX 14

void midpointCircle(int r);
void plotEight(int x, int y);
void plot(int x, int y, int color);
void showStep(int row, int p, int x, int y);
void drawGrid(void);

int main(void)
{
    int driver = VGA, mode = VGAHI;
    int r;
    clrscr();

    printf("Radius of the circle (1 to %d): ", MAX);
    scanf("%d", &r);
    if (r < 1 || r > MAX)
    {
        printf("Please enter a number from 1 to %d.\n", MAX);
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
    midpointCircle(r);

    /* The exact circle, to compare */
    setcolor(WHITE);
    circle(MIDDLE * CELL + 7, MIDDLE * CELL + 7, r * CELL);

    getch();
    closegraph();
    return 0;
}

/* Calculates one eighth of the circle. x and y count from the
   middle of the circle. */
void midpointCircle(int r)
{
    int x = 0, y = r, p = 1 - r, row = 0;

    while (x <= y)
    {
        plotEight(x, y);
        showStep(row, p, x, y);
        row++;

        x++;
        if (p < 0)
        {
            p += 2 * x + 1;
        }
        else
        {
            y--;
            p += 2 * (x - y) + 1;
        }
        delay(500);
    }
}

/* One point gives seven others for free */
void plotEight(int x, int y)
{
    plot(MIDDLE + x, MIDDLE - y, YELLOW);
    plot(MIDDLE + y, MIDDLE - x, LIGHTRED);
    plot(MIDDLE + y, MIDDLE + x, LIGHTGREEN);
    plot(MIDDLE + x, MIDDLE + y, LIGHTCYAN);
    plot(MIDDLE - x, MIDDLE + y, LIGHTMAGENTA);
    plot(MIDDLE - y, MIDDLE + x, LIGHTBLUE);
    plot(MIDDLE - y, MIDDLE - x, BROWN);
    plot(MIDDLE - x, MIDDLE - y, LIGHTGRAY);
}

/* One large square for each point, so that you can see it.
   For a normal circle, use putpixel(x, y, color); */
void plot(int x, int y, int color)
{
    setfillstyle(SOLID_FILL, color);
    bar(x * CELL + 2, y * CELL + 2, x * CELL + 13, y * CELL + 13);
}

/* The table on the right */
void showStep(int row, int p, int x, int y)
{
    char text[40];

    sprintf(text, "%4d   %2d %2d", p, x, y);
    outtextxy(495, 30 + row * 20, text);
}

void drawGrid(void)
{
    int i;

    setcolor(DARKGRAY);
    for (i = 0; i <= 31; i++)
    {
        line(i * CELL, 0, i * CELL, 465);
        line(0, i * CELL, 465, i * CELL);
    }
    setcolor(LIGHTGREEN);
    outtextxy(495, 6, "   p    x  y");
    setcolor(WHITE);
}
