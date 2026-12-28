/*******************************************************
 Statement - Rotate a colored cube in three dimensions
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <graphics.h>
#include <stdio.h>
#include <conio.h>
#include <math.h>
#include <dos.h>

#define SIZE 100
#define DISTANCE 5

/* The eight corners: left or right, up or down, near or far */
int corner[8][3] =
{
    {-1, -1, -1}, {1, -1, -1}, {1, 1, -1}, {-1, 1, -1},
    {-1, -1, 1}, {1, -1, 1}, {1, 1, 1}, {-1, 1, 1}
};

/* The six sides, each with the numbers of its four corners */
int side[6][4] =
{
    {0, 1, 2, 3}, {5, 4, 7, 6}, {4, 0, 3, 7},
    {1, 5, 6, 2}, {4, 5, 1, 0}, {3, 2, 6, 7}
};
int color[6] = {RED, GREEN, BLUE, YELLOW, MAGENTA, CYAN};

int screenX[8], screenY[8];

void rotate(double a, double b);
void drawCube(void);

int main(void)
{
    int driver = VGA, mode = VGAMED, page = 0;
    double a = 0.6, b = 0.5;

    initgraph(&driver, &mode, "C:\\TURBOC3\\BGI");
    if (graphresult() != grOk)
    {
        printf("Graphics mode could not be started.\n");
        getch();
        return 1;
    }

    while (!kbhit())
    {
        rotate(a, b);
        a += 0.05;
        b += 0.03;

        /* Draw on the hidden page, then show this page */
        setactivepage(page);
        cleardevice();
        drawCube();
        setvisualpage(page);
        page = 1 - page;
        delay(20);
    }

    getch();
    closegraph();
    return 0;
}

/* Turns every corner and finds its place on the screen */
void rotate(double a, double b)
{
    int i;
    double x, y, z, depth, zoom;

    for (i = 0; i < 8; i++)
    {
        /* First around the vertical line, then around the
           horizontal one */
        x = corner[i][0] * cos(a) - corner[i][2] * sin(a);
        z = corner[i][0] * sin(a) + corner[i][2] * cos(a);
        y = corner[i][1] * cos(b) - z * sin(b);
        depth = corner[i][1] * sin(b) + z * cos(b);

        /* What is farther away looks smaller */
        zoom = SIZE * DISTANCE / (DISTANCE + depth);
        screenX[i] = 320 + x * zoom;
        screenY[i] = 175 + y * zoom * 0.73;
    }
}

void drawCube(void)
{
    int i, k, n;
    int point[8];
    long turn;

    for (i = 0; i < 6; i++)
    {
        for (k = 0; k < 4; k++)
        {
            n = side[i][k];
            point[k * 2] = screenX[n];
            point[k * 2 + 1] = screenY[n];
        }

        /* We see a side only if its corners run clockwise */
        turn = (long) (point[2] - point[0]) * (point[5] - point[1])
             - (long) (point[4] - point[0]) * (point[3] - point[1]);
        if (turn <= 0)
            continue;

        setcolor(WHITE);
        setfillstyle(SOLID_FILL, color[i]);
        fillpoly(4, point);
        line(point[6], point[7], point[0], point[1]);
    }
}
