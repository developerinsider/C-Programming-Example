/*******************************************************
 Statement - Draw the flag of India in the wind
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <graphics.h>
#include <stdio.h>
#include <conio.h>
#include <math.h>
#include <dos.h>

#define LEFT 150
#define TOP 60
#define WIDTH 360
#define STRIPE 58
#define STRIP 6
#define WAVES 0.024     /* larger: more waves */
#define SHADES 3

/* Red, green and blue parts of each color, from 0 to 63 */
int saffron[3] = {63, 38, 12};
int white[3] = {63, 63, 63};
int green[3] = {5, 34, 2};

double wind = 0;

void mixColors(void);
int wave(int x);
void drawFlag(void);
void drawWheel(void);

int main(void)
{
    int driver = VGA, mode = VGAMED, page = 0;

    initgraph(&driver, &mode, "C:\\TURBOC3\\BGI");
    if (graphresult() != grOk)
    {
        printf("Graphics mode could not be started.\n");
        getch();
        return 1;
    }
    mixColors();

    while (!kbhit())
    {
        /* Draw on the hidden page, then show this page */
        setactivepage(page);
        cleardevice();
        drawFlag();
        drawWheel();
        setvisualpage(page);
        page = 1 - page;
        wind += 0.3;
        delay(10);
    }

    getch();
    closegraph();
    return 0;
}

/* Turbo C++ has no saffron, so we mix it. Colors 1 to 3 become
   saffron, 4 to 6 white and 7 to 9 green, each from dark to
   bright. */
void mixColors(void)
{
    struct palettetype p;
    int i, k, light;
    int *part[3];

    part[0] = saffron;
    part[1] = white;
    part[2] = green;

    getpalette(&p);
    for (i = 0; i < 3; i++)
        for (k = 0; k < SHADES; k++)
        {
            light = 80 + k * 10;
            setrgbpalette(p.colors[1 + i * SHADES + k],
                          part[i][0] * light / 100,
                          part[i][1] * light / 100,
                          part[i][2] * light / 100);
        }
    setrgbpalette(p.colors[10], 0, 0, 32);      /* navy blue */
    setrgbpalette(p.colors[11], 34, 26, 16);    /* pole */
    setrgbpalette(p.colors[0], 28, 44, 58);     /* sky */
}

/* How far the cloth is moved up or down at this place. It is
   tied to the pole, so it hardly moves there. */
int wave(int x)
{
    return sin(x * WAVES - wind) * 16 * x / WIDTH;
}

void drawFlag(void)
{
    int x, i, y, shade;

    setfillstyle(SOLID_FILL, 11);
    bar(LEFT - 8, TOP - 20, LEFT - 1, getmaxy());

    /* Many narrow strips, each a little higher or lower */
    for (x = 0; x < WIDTH; x += STRIP)
    {
        /* The cloth is bright where it rises */
        shade = 1.5 + 1.4 * cos(x * WAVES - wind);
        y = TOP + wave(x);
        for (i = 0; i < 3; i++)
        {
            setfillstyle(SOLID_FILL, 1 + i * SHADES + shade);
            bar(LEFT + x, y, LEFT + x + STRIP - 1, y + STRIPE - 1);
            y += STRIPE;
        }
    }
}

/* The wheel has 24 spokes, and it moves with the cloth */
void drawWheel(void)
{
    int i, x, y, oldX = 0, oldY = 0;
    int middleX = WIDTH / 2;
    int middleY = TOP + STRIPE * 3 / 2;
    double angle;

    setcolor(10);
    for (i = 0; i <= 24; i++)
    {
        angle = i * M_PI / 12;
        x = middleX + cos(angle) * 37;
        y = middleY + sin(angle) * 27 + wave(x);
        line(LEFT + middleX, middleY + wave(middleX), LEFT + x, y);
        if (i > 0)
        {
            line(oldX, oldY, LEFT + x, y);
            line(oldX, oldY + 1, LEFT + x, y + 1);
        }
        oldX = LEFT + x;
        oldY = y;
    }
}
