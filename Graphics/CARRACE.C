/*******************************************************
 Statement - Car race: drive around the other cars
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <graphics.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>
#include <dos.h>

#define LANES 3
#define LANE 90
#define ROAD_X 185
#define CARS 3
#define MY_Y 270

#define LEFT 75
#define RIGHT 77
#define ESCAPE 27

int carLane[CARS], carY[CARS], carColor[CARS];
int myLane = 1, passed = 0, mark = 0;

void newCar(int number, int y);
void drawCar(int lane, int y, int color);
void drawFrame(void);
int drive(void);

int main(void)
{
    /* VGAMED has two pages: draw on one and show the other */
    int driver = VGA, mode = VGAMED;
    int key = 0, page = 0, i, crash = 0;

    initgraph(&driver, &mode, "C:\\TURBOC3\\BGI");
    if (graphresult() != grOk)
    {
        printf("Graphics mode could not be started.\n");
        getch();
        return 1;
    }
    randomize();
    for (i = 0; i < CARS; i++)
        newCar(i, -60 - i * 145);

    while (key != ESCAPE && !crash)
    {
        key = kbhit() ? getch() : 1;
        if (key == 0)    /* an arrow key sends a second code */
        {
            key = getch();
            if (key == LEFT && myLane > 0)
                myLane--;
            if (key == RIGHT && myLane < LANES - 1)
                myLane++;
        }
        crash = drive();

        setactivepage(page);
        drawFrame();
        if (crash)
            outtextxy(260, 170, "Crash! Press a key");
        setvisualpage(page);
        page = 1 - page;
        delay(25);
    }

    getch();
    closegraph();
    return 0;
}

/* A new car comes in above the screen */
void newCar(int number, int y)
{
    int colors[5] = {LIGHTRED, LIGHTBLUE, LIGHTGREEN, WHITE,
                     LIGHTMAGENTA};

    carLane[number] = random(LANES);
    carY[number] = y;
    carColor[number] = colors[random(5)];
}

/* All cars come closer. Returns 1 after a crash. */
int drive(void)
{
    int i, speed = 5 + passed / 5;

    if (speed > 14)
        speed = 14;
    mark = (mark + speed) % 50;
    for (i = 0; i < CARS; i++)
    {
        carY[i] = carY[i] + speed;
        if (carLane[i] == myLane && carY[i] + 52 > MY_Y &&
            carY[i] < MY_Y + 52)
            return 1;
        if (carY[i] > 350)
        {
            passed++;
            newCar(i, carY[i] - 435);
        }
    }
    return 0;
}

void drawFrame(void)
{
    int i, y;
    char text[30];

    cleardevice();
    setfillstyle(SOLID_FILL, GREEN);
    bar(0, 0, ROAD_X - 12, 349);
    bar(ROAD_X + LANES * LANE + 12, 0, 639, 349);

    /* The white lines move, so the road seems to move */
    setfillstyle(SOLID_FILL, WHITE);
    for (i = 1; i < LANES; i++)
        for (y = mark - 50; y < 350; y = y + 50)
            bar(ROAD_X + i * LANE - 2, y < 0 ? 0 : y,
                ROAD_X + i * LANE + 2, y + 24 < 0 ? 0 : y + 24);

    for (i = 0; i < CARS; i++)
        drawCar(carLane[i], carY[i], carColor[i]);
    drawCar(myLane, MY_Y, YELLOW);

    sprintf(text, "Passed: %d", passed);
    outtextxy(20, 20, text);
    outtextxy(20, 40, "Left and right");
    outtextxy(20, 60, "Esc: end");
}

/* Every part is a rectangle: the body, two windows, wheels */
void drawCar(int lane, int y, int color)
{
    int x = ROAD_X + lane * LANE + 24, i;
    int part[7][4] =
    {
        {-4, 6, 0, 16}, {42, 6, 46, 16}, {-4, 36, 0, 46},
        {42, 36, 46, 46}, {0, 0, 42, 52}, {6, 12, 36, 20},
        {6, 36, 36, 42}
    };

    if (y + 52 < 0)
        return;    /* not on the screen yet */
    for (i = 0; i < 7; i++)
    {
        setfillstyle(SOLID_FILL, i == 4 ? color : DARKGRAY);
        if (y + part[i][3] >= 0)
            bar(x + part[i][0], y + part[i][1] < 0 ? 0 :
                y + part[i][1], x + part[i][2], y + part[i][3]);
    }
}
