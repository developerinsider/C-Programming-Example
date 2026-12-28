/*******************************************************
 Statement - Cut a polygon at a window with the algorithm
             of Sutherland and Hodgman
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <graphics.h>
#include <stdio.h>
#include <conio.h>
#include <dos.h>

/* The window */
#define X1 170
#define X2 470
#define Y1 110
#define Y2 360

#define MAX 30

/* The corners of the polygon, x and y */
int point[MAX][2] =
{
    {320, 30}, {400, 170}, {590, 180}, {450, 270}, {510, 420},
    {330, 340}, {130, 400}, {210, 250}, {60, 130}, {250, 160}
};
int count = 10;

int isInside(int edge, int x, int y);
void clip(int edge);
void addCrossing(int edge, int a[2], int b[2], int result[2]);
void draw(char text[]);

int main(void)
{
    int driver = VGA, mode = VGAHI;
    int edge;
    char *text[4] = {"left", "right", "upper", "lower"};
    char title[60];

    initgraph(&driver, &mode, "C:\\TURBOC3\\BGI");
    if (graphresult() != grOk)
    {
        printf("Graphics mode could not be started.\n");
        getch();
        return 1;
    }

    draw("The polygon and the window");
    delay(1500);

    /* One edge of the window after the other */
    for (edge = 0; edge < 4; edge++)
    {
        clip(edge);
        sprintf(title, "After the %s edge: %d corners",
                text[edge], count);
        draw(title);
        delay(1500);
    }

    getch();
    closegraph();
    return 0;
}

int isInside(int edge, int x, int y)
{
    switch (edge)
    {
        case 0:  return x >= X1;
        case 1:  return x <= X2;
        case 2:  return y >= Y1;
        default: return y <= Y2;
    }
}

/* Goes around the polygon and keeps only what is inside */
void clip(int edge)
{
    int result[MAX][2];
    int i, next, now, then, n = 0;

    for (i = 0; i < count; i++)
    {
        next = (i + 1) % count;
        now = isInside(edge, point[i][0], point[i][1]);
        then = isInside(edge, point[next][0], point[next][1]);

        if (now)
        {
            result[n][0] = point[i][0];
            result[n][1] = point[i][1];
            n++;
        }

        /* The side crosses the edge: a new corner is there */
        if (now != then)
        {
            addCrossing(edge, point[i], point[next], result[n]);
            n++;
        }
    }

    for (i = 0; i < n; i++)
    {
        point[i][0] = result[i][0];
        point[i][1] = result[i][1];
    }
    count = n;
}

/* Finds the point where the side from a to b meets the edge */
void addCrossing(int edge, int a[2], int b[2], int result[2])
{
    double part;
    int x = edge == 0 ? X1 : X2;
    int y = edge == 2 ? Y1 : Y2;

    if (edge < 2)
    {
        part = (double) (x - a[0]) / (b[0] - a[0]);
        result[0] = x;
        result[1] = a[1] + part * (b[1] - a[1]);
    }
    else
    {
        part = (double) (y - a[1]) / (b[1] - a[1]);
        result[0] = a[0] + part * (b[0] - a[0]);
        result[1] = y;
    }
}

void draw(char text[])
{
    int i, next;

    cleardevice();
    setcolor(YELLOW);
    setfillstyle(SOLID_FILL, BLUE);
    if (count > 2)
    {
        fillpoly(count, point[0]);
        next = count - 1;
        line(point[next][0], point[next][1],
             point[0][0], point[0][1]);
    }
    for (i = 0; i < count; i++)
        rectangle(point[i][0] - 3, point[i][1] - 3,
                  point[i][0] + 3, point[i][1] + 3);

    setcolor(WHITE);
    rectangle(X1, Y1, X2, Y2);
    outtextxy(10, 460, text);
}
