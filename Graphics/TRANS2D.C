/*******************************************************
 Statement - Move, scale, rotate, reflect and shear a shape
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <graphics.h>
#include <stdio.h>
#include <conio.h>
#include <math.h>
#include <dos.h>

#define CORNERS 10
#define STEPS 20

/* The letter F. It looks different from every side */
double shape[CORNERS][2] =
{
    {20, 20}, {20, 110}, {80, 110}, {80, 92}, {40, 92},
    {40, 74}, {68, 74}, {68, 56}, {40, 56}, {40, 20}
};

double matrix[2][3];

void setMatrix(int kind, double t);
void drawShape(int color, int moved);
void drawFrame(int kind, int page);

int main(void)
{
    int driver = VGA, mode = VGAMED;
    int kind = 0, step, page = 0;

    initgraph(&driver, &mode, "C:\\TURBOC3\\BGI");
    if (graphresult() != grOk)
    {
        printf("Graphics mode could not be started.\n");
        getch();
        return 1;
    }

    while (!kbhit())
    {
        for (step = 0; step <= STEPS; step++)
        {
            setMatrix(kind, (double) step / STEPS);
            drawFrame(kind, page);
            page = 1 - page;
            delay(step == STEPS ? 1200 : 30);
        }
        kind = (kind + 1) % 5;
    }

    getch();
    closegraph();
    return 0;
}

/* t goes from 0 (nothing happens) to 1 (finished) */
void setMatrix(int kind, double t)
{
    double angle = t * 3.14159 / 2;

    /* This matrix changes nothing */
    matrix[0][0] = 1;  matrix[0][1] = 0;  matrix[0][2] = 0;
    matrix[1][0] = 0;  matrix[1][1] = 1;  matrix[1][2] = 0;

    switch (kind)
    {
        case 0:     /* move */
            matrix[0][2] = 110 * t;
            matrix[1][2] = 40 * t;
            break;
        case 1:     /* scale */
            matrix[0][0] = 1 + 0.5 * t;
            matrix[1][1] = 1 + 0.5 * t;
            break;
        case 2:     /* rotate */
            matrix[0][0] = cos(angle);
            matrix[0][1] = -sin(angle);
            matrix[1][0] = sin(angle);
            matrix[1][1] = cos(angle);
            break;
        case 3:     /* reflect */
            matrix[0][0] = 1 - 2 * t;
            break;
        case 4:     /* shear */
            matrix[0][1] = 0.8 * t;
            break;
    }
}

void drawShape(int color, int moved)
{
    int point[2 * CORNERS + 2];
    int i;
    double x, y, oldX;

    for (i = 0; i <= CORNERS; i++)
    {
        x = shape[i % CORNERS][0];
        y = shape[i % CORNERS][1];
        if (moved)
        {
            /* Row times column, for every corner */
            oldX = x;
            x = matrix[0][0] * x + matrix[0][1] * y
              + matrix[0][2];
            y = matrix[1][0] * oldX + matrix[1][1] * y
              + matrix[1][2];
        }

        /* On the screen, y grows downward */
        point[2 * i] = 300 + x * 1.6;
        point[2 * i + 1] = 235 - y * 1.17;
    }

    setcolor(color);
    setlinestyle(SOLID_LINE, 0, moved ? THICK_WIDTH : NORM_WIDTH);
    drawpoly(CORNERS + 1, point);
    setlinestyle(SOLID_LINE, 0, NORM_WIDTH);
}

void drawFrame(int kind, int page)
{
    char *name[5] = {"Move (translation)", "Scale", "Rotate",
                     "Reflect (mirror)", "Shear"};
    char text[60];
    int i;

    setactivepage(page);
    cleardevice();
    setcolor(DARKGRAY);
    line(40, 235, 600, 235);
    line(300, 20, 300, 340);

    drawShape(LIGHTGRAY, 0);
    drawShape(YELLOW, 1);

    setcolor(WHITE);
    outtextxy(20, 14, name[kind]);
    for (i = 0; i < 2; i++)
    {
        sprintf(text, "%6.2f %6.2f %6.1f", matrix[i][0],
                matrix[i][1], matrix[i][2]);
        outtextxy(20, 40 + i * 14, text);
    }
    outtextxy(20, 68, "  0.00   0.00    1.0");
    setvisualpage(page);
}
