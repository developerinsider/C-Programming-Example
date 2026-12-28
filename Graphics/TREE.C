/*******************************************************
 Statement - Let a tree grow with recursion
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <graphics.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>
#include <math.h>
#include <dos.h>

#define LEVELS 10
#define ESCAPE 27

void drawBranch(double x, double y, double angle,
                double length, int level);
void drawLeaf(int x, int y);

int main(void)
{
    int driver = DETECT, mode;

    initgraph(&driver, &mode, "C:\\TURBOC3\\BGI");
    if (graphresult() != grOk)
    {
        printf("Graphics mode could not be started.\n");
        getch();
        return 1;
    }
    randomize();

    do
    {
        cleardevice();
        setfillstyle(SOLID_FILL, GREEN);
        bar(0, 450, getmaxx(), getmaxy());
        setcolor(WHITE);
        outtextxy(20, 20, "Any key: new tree   Esc: end");

        /* 90 degrees is straight up */
        drawBranch(320, 450, 90, 88, LEVELS);
    } while (getch() != ESCAPE);

    closegraph();
    return 0;
}

/* A branch is a line with two smaller branches at its end */
void drawBranch(double x, double y, double angle,
                double length, int level)
{
    double endX = x + cos(angle * M_PI / 180) * length;
    double endY = y - sin(angle * M_PI / 180) * length;
    int i, width = level / 2;

    if (level == 0)
    {
        drawLeaf(x, y);
        return;
    }

    /* Several lines side by side make a thick branch */
    setcolor(BROWN);
    for (i = -width; i <= width; i++)
        line(x + i, y, endX + i * 0.7, endY);
    delay(2);

    drawBranch(endX, endY, angle + 12 + random(20),
               length * (70 + random(16)) / 100, level - 1);
    drawBranch(endX, endY, angle - 12 - random(20),
               length * (70 + random(16)) / 100, level - 1);
}

void drawLeaf(int x, int y)
{
    int color = random(3) == 0 ? LIGHTGREEN : GREEN;

    setcolor(color);
    setfillstyle(SOLID_FILL, color);
    fillellipse(x, y, 3, 2);
}
