/*******************************************************
 Statement - Draw an ellipse with the midpoint algorithm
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

void midpointEllipse(long a, long b);
void plotFour(int x, int y, int color);
void plot(int x, int y);
void drawGrid(void);

int main(void)
{
    int driver = VGA, mode = VGAHI;
    int a, b;
    clrscr();

    printf("Half of the width (1 to %d): ", MAX);
    scanf("%d", &a);
    printf("Half of the height (2 to %d): ", MAX);
    scanf("%d", &b);
    if (a < 1 || a > MAX || b < 2 || b > MAX)
    {
        printf("These numbers are too small or too large.\n");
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
    midpointEllipse(a, b);

    /* The exact ellipse, to compare */
    setcolor(WHITE);
    ellipse(MIDDLE * CELL + 7, MIDDLE * CELL + 7, 0, 360,
            a * CELL, b * CELL);

    getch();
    closegraph();
    return 0;
}

/* Calculates one quarter of the ellipse in two parts */
void midpointEllipse(long a, long b)
{
    long aa = a * a, bb = b * b;
    long x = 0, y = b;
    float p = bb - aa * b + aa / 4.0;

    /* Part 1, the flat part: x grows with every step */
    while (bb * x <= aa * y)
    {
        plotFour(x, y, YELLOW);
        x++;
        if (p < 0)
        {
            p += 2 * bb * x + bb;
        }
        else
        {
            y--;
            p += 2 * bb * x - 2 * aa * y + bb;
        }
        delay(250);
    }

    /* Part 2, the steep part: y shrinks with every step */
    p = bb * (x + 0.5) * (x + 0.5) + aa * (y - 1) * (y - 1)
      - aa * bb;
    while (y >= 0)
    {
        plotFour(x, y, LIGHTCYAN);
        y--;
        if (p > 0)
        {
            p += aa - 2 * aa * y;
        }
        else
        {
            x++;
            p += 2 * bb * x - 2 * aa * y + aa;
        }
        delay(250);
    }
}

/* One point gives three others for free */
void plotFour(int x, int y, int color)
{
    setfillstyle(SOLID_FILL, color);
    plot(MIDDLE + x, MIDDLE - y);
    plot(MIDDLE - x, MIDDLE - y);
    plot(MIDDLE + x, MIDDLE + y);
    plot(MIDDLE - x, MIDDLE + y);
}

/* One large square for each point, so that you can see it */
void plot(int x, int y)
{
    bar(x * CELL + 2, y * CELL + 2, x * CELL + 13, y * CELL + 13);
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
    setcolor(YELLOW);
    outtextxy(480, 30, "Part 1: flat");
    setcolor(LIGHTCYAN);
    outtextxy(480, 50, "Part 2: steep");
}
