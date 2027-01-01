/*******************************************************
 Statement - Move, scale and rotate a box in three dimensions
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <graphics.h>
#include <stdio.h>
#include <conio.h>
#include <math.h>
#include <dos.h>

#define CORNERS 8
#define STEPS 20

double matrix[3][4];

void setMatrix(int kind, double t);
void drawBox(int color, int moved);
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
    double c = cos(t * 3.14159 / 2), s = sin(t * 3.14159 / 2);
    int i, j;

    /* This matrix changes nothing */
    for (i = 0; i < 3; i++)
        for (j = 0; j < 4; j++)
            matrix[i][j] = i == j;

    switch (kind)
    {
        case 0:     /* move */
            matrix[0][3] = 60 * t;
            matrix[1][3] = 50 * t;
            matrix[2][3] = 20 * t;
            break;
        case 1:     /* scale */
            matrix[0][0] = matrix[1][1] = 1 + 0.6 * t;
            matrix[2][2] = 1 + 0.6 * t;
            break;
        case 2:     /* rotate around the x line */
            matrix[1][1] = matrix[2][2] = c;
            matrix[1][2] = -s;
            matrix[2][1] = s;
            break;
        case 3:     /* rotate around the y line */
            matrix[0][0] = matrix[2][2] = c;
            matrix[0][2] = s;
            matrix[2][0] = -s;
            break;
        case 4:     /* rotate around the z line */
            matrix[0][0] = matrix[1][1] = c;
            matrix[0][1] = -s;
            matrix[1][0] = s;
            break;
    }
}

/* The place of a point in space on the flat screen */
int screenX(double p[3])
{
    return (int) (320 + (p[0] - p[2]) * 1.3);
}

int screenY(double p[3])
{
    /* On the screen, y grows downward */
    return (int) (200 - p[1] * 1.1 + (p[0] + p[2]) * 0.5);
}

void drawBox(int color, int moved)
{
    int x[CORNERS], y[CORNERS], i, row, bit;
    double from[3], to[3];

    for (i = 0; i < CORNERS; i++)
    {
        /* The bits of i choose left or right, below or above,
           back or front */
        from[0] = i & 1 ? 90 : 20;
        from[1] = i & 2 ? 70 : 20;
        from[2] = i & 4 ? 60 : 20;
        for (row = 0; row < 3; row++)
        {
            to[row] = from[row];
            if (moved)    /* row times column, for each corner */
                to[row] = matrix[row][0] * from[0]
                        + matrix[row][1] * from[1]
                        + matrix[row][2] * from[2]
                        + matrix[row][3];
        }
        x[i] = screenX(to);
        y[i] = screenY(to);
    }

    /* An edge connects two corners that differ in one bit */
    setcolor(color);
    setlinestyle(SOLID_LINE, 0, moved ? THICK_WIDTH : NORM_WIDTH);
    for (i = 0; i < CORNERS; i++)
        for (bit = 1; bit < CORNERS; bit = bit * 2)
            if (!(i & bit))
                line(x[i], y[i], x[i | bit], y[i | bit]);
    setlinestyle(SOLID_LINE, 0, NORM_WIDTH);
}

void drawFrame(int kind, int page)
{
    char *name[5] = {"Move (translation)", "Scale",
                     "Rotate around x", "Rotate around y",
                     "Rotate around z"};
    double zero[3] = {0, 0, 0}, end[3];
    char text[60];
    int i, k;

    setactivepage(page);
    cleardevice();

    /* The three lines x, y and z */
    for (i = 0; i < 3; i++)
    {
        for (k = 0; k < 3; k++)
            end[k] = k == i ? 160 : 0;
        setcolor(DARKGRAY);
        line(screenX(zero), screenY(zero), screenX(end),
             screenY(end));
        sprintf(text, "%c", 'x' + i);
        setcolor(WHITE);
        outtextxy(screenX(end) + 5, screenY(end), text);
    }

    drawBox(LIGHTGRAY, 0);
    drawBox(YELLOW, 1);

    setcolor(WHITE);
    outtextxy(20, 14, name[kind]);
    for (i = 0; i < 3; i++)
    {
        sprintf(text, "%6.2f %6.2f %6.2f %6.1f", matrix[i][0],
                matrix[i][1], matrix[i][2], matrix[i][3]);
        outtextxy(20, 40 + i * 14, text);
    }
    outtextxy(20, 82, "  0.00   0.00   0.00    1.0");
    setvisualpage(page);
}
