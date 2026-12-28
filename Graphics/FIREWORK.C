/*******************************************************
 Statement - Show colorful fireworks at night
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

#define ROCKETS 6
#define SPARKS 90
#define LIFE 50
#define GRAVITY 0.12

struct spark
{
    float x, y, xSpeed, ySpeed;
};

struct rocket
{
    int x, y, top;      /* place, and height of the explosion */
    int age;            /* 0 while the rocket flies up */
    int color;
};

struct rocket rockets[ROCKETS];
struct spark sparks[ROCKETS][SPARKS];

void start(int n);
void explode(int n);
void drawSparks(int n, int color);
void move(int n);

int main(void)
{
    int driver = DETECT, mode, n;

    initgraph(&driver, &mode, "C:\\TURBOC3\\BGI");
    if (graphresult() != grOk)
    {
        printf("Graphics mode could not be started.\n");
        getch();
        return 1;
    }
    randomize();
    for (n = 0; n < ROCKETS; n++)
    {
        start(n);
        rockets[n].y += n * 160;    /* one after the other */
    }

    while (!kbhit())
    {
        for (n = 0; n < ROCKETS; n++)
            move(n);
        delay(25);
    }

    getch();
    closegraph();
    return 0;
}

/* A new rocket waits below the screen */
void start(int n)
{
    rockets[n].x = 80 + random(480);
    rockets[n].y = getmaxy() + random(150);
    rockets[n].top = 80 + random(160);
    rockets[n].age = 0;
    rockets[n].color = LIGHTGREEN + random(5);
}

void move(int n)
{
    struct rocket *r = &rockets[n];
    int i;

    if (r->age == 0)
    {
        /* Fly up and leave no trace */
        setcolor(BLACK);
        line(r->x, r->y, r->x, r->y + 12);
        r->y -= 11;
        setcolor(WHITE);
        line(r->x, r->y, r->x, r->y + 12);
        if (r->y < r->top)
        {
            setcolor(BLACK);
            line(r->x, r->y, r->x, r->y + 12);
            explode(n);
        }
        return;
    }

    drawSparks(n, BLACK);
    if (++r->age > LIFE)
    {
        start(n);
        return;
    }
    for (i = 0; i < SPARKS; i++)
    {
        sparks[n][i].x += sparks[n][i].xSpeed;
        sparks[n][i].y += sparks[n][i].ySpeed;
        sparks[n][i].ySpeed += GRAVITY;
    }
    /* Colors 9 to 15 are bright. Minus 8, they are dark. */
    drawSparks(n, r->age < 32 ? r->color : r->color - 8);
}

/* All sparks begin at one point and fly in all directions */
void explode(int n)
{
    int i;
    double angle, speed;

    rockets[n].age = 1;
    for (i = 0; i < SPARKS; i++)
    {
        angle = random(628) / 100.0;
        speed = 1 + random(400) / 100.0;
        sparks[n][i].x = rockets[n].x;
        sparks[n][i].y = rockets[n].y;
        sparks[n][i].xSpeed = cos(angle) * speed;
        sparks[n][i].ySpeed = sin(angle) * speed;
    }
}

/* Every spark is a short line that points back */
void drawSparks(int n, int color)
{
    struct spark *s;
    int i;

    setcolor(color);
    for (i = 0; i < SPARKS; i++)
    {
        s = &sparks[n][i];
        line(s->x, s->y,
             s->x - s->xSpeed * 4, s->y - s->ySpeed * 4);
    }
}
