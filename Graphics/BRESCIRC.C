/*******************************************************
 Statement - Draw circles with Bresenham's algorithm
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <graphics.h>
#include <stdio.h>
#include <conio.h>
#include <dos.h>

#define CIRCLES 6

void bresenhamCircle(int middleX, int middleY, int r);
void plotEight(int middleX, int middleY, int x, int y);
void plot(int x, int y);

int main(void)
{
    int driver = VGA, mode = VGAHI;
    int i;

    initgraph(&driver, &mode, "C:\\TURBOC3\\BGI");
    if (graphresult() != grOk)
    {
        printf("Graphics mode could not be started.\n");
        getch();
        return 1;
    }

    /* Colors 9 to 14 are the bright ones */
    for (i = 0; i < CIRCLES; i++)
    {
        setfillstyle(SOLID_FILL, 9 + i);
        bresenhamCircle(320, 240, 40 + i * 35);
    }

    getch();
    closegraph();
    return 0;
}

/* Calculates one eighth of the circle, only with whole numbers */
void bresenhamCircle(int middleX, int middleY, int r)
{
    int x = 0, y = r;
    int d = 3 - 2 * r;

    while (x <= y)
    {
        plotEight(middleX, middleY, x, y);

        if (d < 0)
        {
            d += 4 * x + 6;
        }
        else
        {
            d += 4 * (x - y) + 10;
            y--;
        }
        x++;
        delay(6);
    }
}

/* The other seven eighths are copies of the first one */
void plotEight(int middleX, int middleY, int x, int y)
{
    plot(middleX + x, middleY - y);
    plot(middleX + y, middleY - x);
    plot(middleX + y, middleY + x);
    plot(middleX + x, middleY + y);
    plot(middleX - x, middleY + y);
    plot(middleX - y, middleY + x);
    plot(middleX - y, middleY - x);
    plot(middleX - x, middleY - y);
}

/* 3 x 3 points, so that the circle is easier to see. For a
   thin circle, use putpixel(x, y, color); */
void plot(int x, int y)
{
    bar(x - 1, y - 1, x + 1, y + 1);
}
