/*******************************************************
 Statement - Fill a polygon with the scan line algorithm
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <graphics.h>
#include <stdio.h>
#include <conio.h>
#include <dos.h>

#define CORNERS 10

/* The corners of a star, x and y */
int point[CORNERS][2] =
{
    {320, 35}, {372, 179}, {524, 184}, {404, 277}, {446, 424},
    {320, 338}, {194, 424}, {236, 277}, {116, 184}, {268, 179}
};

void scanFill(void);
int findCrossings(int y, int cross[]);
void sort(int number[], int count);
void showLine(int y, int cross[], int count);

int main(void)
{
    int driver = VGA, mode = VGAHI;
    int i, next;

    initgraph(&driver, &mode, "C:\\TURBOC3\\BGI");
    if (graphresult() != grOk)
    {
        printf("Graphics mode could not be started.\n");
        getch();
        return 1;
    }

    for (i = 0; i < CORNERS; i++)
    {
        next = (i + 1) % CORNERS;
        line(point[i][0], point[i][1],
             point[next][0], point[next][1]);
    }
    scanFill();

    getch();
    closegraph();
    return 0;
}

/* Goes through the picture from top to bottom, line by line */
void scanFill(void)
{
    int cross[CORNERS];
    int y, i, count;

    for (y = 0; y < 480; y++)
    {
        count = findCrossings(y, cross);
        if (count == 0)
            continue;
        sort(cross, count);
        showLine(y, cross, count);

        /* Inside is between crossing 1 and 2, 3 and 4 ... */
        setcolor(YELLOW);
        for (i = 0; i < count; i += 2)
            line(cross[i], y, cross[i + 1], y);
        delay(10);
    }
}

/* Finds every x where the line at this height meets an edge */
int findCrossings(int y, int cross[])
{
    int i, next, x1, y1, x2, y2, count = 0;

    for (i = 0; i < CORNERS; i++)
    {
        next = (i + 1) % CORNERS;
        x1 = point[i][0];
        y1 = point[i][1];
        x2 = point[next][0];
        y2 = point[next][1];

        /* One end is above the line and the other one is not */
        if ((y1 <= y) != (y2 <= y))
        {
            cross[count] = x1 + (long) (y - y1) * (x2 - x1)
                         / (y2 - y1);
            count++;
        }
    }
    return count;
}

void sort(int number[], int count)
{
    int i, k, old;

    for (i = 0; i < count - 1; i++)
    {
        for (k = i + 1; k < count; k++)
        {
            if (number[k] < number[i])
            {
                old = number[i];
                number[i] = number[k];
                number[k] = old;
            }
        }
    }
}

void showLine(int y, int cross[], int count)
{
    char text[20];
    int i;

    setfillstyle(SOLID_FILL, BLACK);
    bar(10, 10, 190, 50);
    setcolor(WHITE);
    sprintf(text, "Line y = %d", y);
    outtextxy(10, 10, text);
    setcolor(LIGHTCYAN);
    for (i = 0; i < count; i++)
    {
        sprintf(text, "%d", cross[i]);
        outtextxy(10 + i * 40, 30, text);
    }
}
