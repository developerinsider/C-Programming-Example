/*******************************************************
 Statement - Draw an analog clock with the real time
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <graphics.h>
#include <stdio.h>
#include <conio.h>
#include <math.h>
#include <dos.h>

#define CENTER_X 320
#define CENTER_Y 240
#define RADIUS 210
#define PI 3.14159

void drawFace(void);
void drawHand(double turn, int length, int width, int color);

int main(void)
{
    int driver = DETECT, mode;
    int second = -1;
    double hour, minute;
    struct time now;

    initgraph(&driver, &mode, "C:\\TURBOC3\\BGI");
    if (graphresult() != grOk)
    {
        printf("Graphics mode could not be started.\n");
        getch();
        return 1;
    }
    drawFace();

    while (!kbhit())
    {
        delay(50);
        gettime(&now);
        if (now.ti_sec == second)
            continue;
        second = now.ti_sec;

        /* Erase all hands with one black circle */
        setcolor(BLACK);
        setfillstyle(SOLID_FILL, BLACK);
        fillellipse(CENTER_X, CENTER_Y, 150, 150);

        /* One turn is 1. At half past six, the hour hand
           has made 6.5 of 12 steps. */
        minute = now.ti_min + second / 60.0;
        hour = now.ti_hour % 12 + minute / 60;
        drawHand(hour / 12, 95, 7, WHITE);
        drawHand(minute / 60, 135, 5, WHITE);
        drawHand(second / 60.0, 145, 2, YELLOW);
    }

    getch();
    closegraph();
    return 0;
}

void drawFace(void)
{
    char number[3];
    int i, size;
    double angle;

    setcolor(YELLOW);
    setlinestyle(SOLID_LINE, 0, THICK_WIDTH);
    circle(CENTER_X, CENTER_Y, RADIUS);
    setlinestyle(SOLID_LINE, 0, NORM_WIDTH);

    settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 4);
    settextjustify(CENTER_TEXT, CENTER_TEXT);
    for (i = 1; i <= 60; i++)
    {
        /* Every fifth point is larger and gets a number */
        angle = i / 60.0 * 2 * PI;
        size = i % 5 == 0 ? 4 : 1;
        setcolor(WHITE);
        setfillstyle(SOLID_FILL, WHITE);
        fillellipse(CENTER_X + sin(angle) * (RADIUS - 14),
                    CENTER_Y - cos(angle) * (RADIUS - 14),
                    size, size);
        if (i % 5 == 0)
        {
            sprintf(number, "%d", i / 5);
            outtextxy(CENTER_X + sin(angle) * (RADIUS - 42),
                      CENTER_Y - cos(angle) * (RADIUS - 42) - 4,
                      number);
        }
    }
}

/* A hand has four corners: the tip, two sides and a short tail */
void drawHand(double turn, int length, int width, int color)
{
    double angle = turn * 2 * PI;
    double x = sin(angle), y = -cos(angle);
    int corner[8];

    corner[0] = CENTER_X + x * length;
    corner[1] = CENTER_Y + y * length;
    corner[2] = CENTER_X - y * width;
    corner[3] = CENTER_Y + x * width;
    corner[4] = CENTER_X - x * length / 5;
    corner[5] = CENTER_Y - y * length / 5;
    corner[6] = CENTER_X + y * width;
    corner[7] = CENTER_Y - x * width;

    setcolor(color);
    setfillstyle(SOLID_FILL, color);
    fillpoly(4, corner);
}
