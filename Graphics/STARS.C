/*******************************************************
 Statement - Fly through the stars
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <graphics.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>
#include <dos.h>

#define STARS 300
#define FAR_AWAY 400
#define SPEED 9

struct star
{
    int x, y, distance;
    int oldX, oldY;         /* the last place on the screen */
    int newX, newY;
};

struct star stars[STARS];

void newStar(struct star *s, int distance);
void drawStar(struct star *s, int color);
void findPlace(struct star *s);

int main(void)
{
    int driver = DETECT, mode, i;
    struct star *s;

    initgraph(&driver, &mode, "C:\\TURBOC3\\BGI");
    if (graphresult() != grOk)
    {
        printf("Graphics mode could not be started.\n");
        getch();
        return 1;
    }
    randomize();
    for (i = 0; i < STARS; i++)
        newStar(&stars[i], 20 + random(FAR_AWAY - 20));

    while (!kbhit())
    {
        for (i = 0; i < STARS; i++)
        {
            s = &stars[i];
            drawStar(s, BLACK);
            s->oldX = s->newX;
            s->oldY = s->newY;
            s->distance -= SPEED;
            if (s->distance > SPEED)
                findPlace(s);

            /* A star that has left the screen, or is behind us,
               begins far away again */
            if (s->distance <= SPEED || s->newX < 0 || s->newY < 0
                || s->newX > getmaxx() || s->newY > getmaxy())
                newStar(s, FAR_AWAY);

            if (s->distance > 300)
                drawStar(s, DARKGRAY);
            else if (s->distance > 180)
                drawStar(s, LIGHTGRAY);
            else
                drawStar(s, WHITE);
        }
        delay(20);
    }

    getch();
    closegraph();
    return 0;
}

void newStar(struct star *s, int distance)
{
    s->x = random(2400) - 1200;
    s->y = random(1800) - 900;
    s->distance = distance;
    findPlace(s);
    s->oldX = s->newX;
    s->oldY = s->newY;
}

/* Dividing by the distance is the whole trick. The nearer
   a star is, the farther it moves away from the middle. */
void findPlace(struct star *s)
{
    s->newX = 320 + 100L * s->x / s->distance;
    s->newY = 240 + 100L * s->y / s->distance;
}

/* A line from the last place to the new one looks like speed */
void drawStar(struct star *s, int color)
{
    setcolor(color);
    setlinestyle(SOLID_LINE, 0,
                 s->distance < 130 ? THICK_WIDTH : NORM_WIDTH);
    line(s->oldX, s->oldY, s->newX, s->newY);
}
