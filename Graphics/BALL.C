/*******************************************************
 Statement - Let a ball bounce like in real life
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <graphics.h>
#include <stdio.h>
#include <conio.h>
#include <dos.h>

#define RADIUS 30
#define FLOOR 290
#define GRAVITY 0.7
#define BOUNCE 0.88

void drawRoom(int x, int height);
void drawBall(int x, int y);

int main(void)
{
    int driver = VGA, mode = VGAMED, page = 0;
    double x = 60, height = 200, xSpeed = 4, speed = 0;

    initgraph(&driver, &mode, "C:\\TURBOC3\\BGI");
    if (graphresult() != grOk)
    {
        printf("Graphics mode could not be started.\n");
        getch();
        return 1;
    }

    while (!kbhit())
    {
        /* Gravity pulls the ball down, faster and faster */
        speed -= GRAVITY;
        height += speed;
        x += xSpeed;

        /* The floor throws it back, but a little slower */
        if (height < 0)
        {
            height = 0;
            speed = -speed * BOUNCE;
            if (speed < 3)
                speed = 18;     /* a new kick */
        }
        if (x < RADIUS || x > getmaxx() - RADIUS)
            xSpeed = -xSpeed;

        /* Draw on the hidden page, then show this page */
        setactivepage(page);
        cleardevice();
        drawRoom(x, height);
        drawBall(x, FLOOR - 22 - height);
        setvisualpage(page);
        page = 1 - page;
        delay(20);
    }

    getch();
    closegraph();
    return 0;
}

/* The shadow gets smaller when the ball is higher */
void drawRoom(int x, int height)
{
    int size = RADIUS - height / 12;

    setfillstyle(SOLID_FILL, BLUE);
    bar(0, FLOOR - 25, getmaxx(), getmaxy());
    setcolor(BLACK);
    setfillstyle(SOLID_FILL, BLACK);
    fillellipse(x, FLOOR, size, size / 5);
    setcolor(WHITE);
    outtextxy(20, 15, "Press a key to stop");
}

/* Three circles inside each other make the ball look round */
void drawBall(int x, int y)
{
    setcolor(RED);
    setfillstyle(SOLID_FILL, RED);
    fillellipse(x, y, RADIUS, 22);
    setcolor(LIGHTRED);
    setfillstyle(SOLID_FILL, LIGHTRED);
    fillellipse(x - 5, y - 4, 20, 14);
    setcolor(WHITE);
    setfillstyle(SOLID_FILL, WHITE);
    fillellipse(x - 11, y - 9, 5, 3);
}
