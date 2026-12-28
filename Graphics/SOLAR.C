/*******************************************************
 Statement - Let the planets fly around the sun
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <graphics.h>
#include <stdio.h>
#include <conio.h>
#include <math.h>
#include <dos.h>

#define PLANETS 8
#define SUN_X 320
#define SUN_Y 175

struct planet
{
    char *name;
    int distance;       /* from the sun, not to scale */
    int size;
    int color;
    double year;        /* days for one way around the sun */
};

struct planet planets[PLANETS] =
{
    {"Mercury", 40, 3, LIGHTGRAY, 88},
    {"Venus", 64, 5, YELLOW, 225},
    {"Earth", 90, 5, LIGHTBLUE, 365},
    {"Mars", 116, 4, LIGHTRED, 687},
    {"Jupiter", 152, 13, BROWN, 4333},
    {"Saturn", 190, 11, YELLOW, 10759},
    {"Uranus", 222, 8, LIGHTCYAN, 30687},
    {"Neptune", 250, 8, BLUE, 60190}
};

void drawSun(double day);
void drawPlanet(struct planet *p, double day);

int main(void)
{
    int driver = VGA, mode = VGAMED, page = 0, i;
    double day = 0;

    initgraph(&driver, &mode, "C:\\TURBOC3\\BGI");
    if (graphresult() != grOk)
    {
        printf("Graphics mode could not be started.\n");
        getch();
        return 1;
    }

    while (!kbhit())
    {
        /* Draw on the hidden page, then show this page */
        setactivepage(page);
        cleardevice();
        drawSun(day);
        for (i = 0; i < PLANETS; i++)
            drawPlanet(&planets[i], day);
        setvisualpage(page);
        page = 1 - page;

        day += 2;
        delay(10);
    }

    getch();
    closegraph();
    return 0;
}

void drawSun(double day)
{
    char text[30];

    setcolor(YELLOW);
    setfillstyle(SOLID_FILL, YELLOW);
    fillellipse(SUN_X, SUN_Y, 18, 13);

    sprintf(text, "Day %.0f", day);
    setcolor(WHITE);
    outtextxy(20, 15, text);
}

void drawPlanet(struct planet *p, double day)
{
    double angle;
    int x, y;

    /* Every planet starts at another place. After one year,
       it has made one full turn. */
    angle = p->distance + day / p->year * 2 * M_PI;

    /* We look at the orbits at an angle, so they are flat */
    setcolor(DARKGRAY);
    ellipse(SUN_X, SUN_Y, 0, 360, p->distance,
            p->distance * 0.6);

    x = SUN_X + cos(angle) * p->distance;
    y = SUN_Y - sin(angle) * p->distance * 0.6;
    setcolor(p->color);
    setfillstyle(SOLID_FILL, p->color);
    fillellipse(x, y, p->size, p->size * 0.73);
    if (p->size == 11)      /* only Saturn has this ring */
        ellipse(x, y, 0, 360, 20, 5);

    /* The name stands on the side away from the sun */
    if (x < SUN_X)
        x -= p->size + 4 + textwidth(p->name);
    else
        x += p->size + 4;
    y += y < SUN_Y ? -12 : 6;
    setcolor(WHITE);
    outtextxy(x, y, p->name);
}
