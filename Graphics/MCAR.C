/*******************************************************
 Statement - Draw a moving car
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <graphics.h>
#include <stdio.h>
#include <conio.h>
#include <dos.h>

#define CAR_WIDTH 160
#define STEP 5

void drawCar(int x, int color);

int main(void)
{
    int driver = DETECT, mode;
    int x;

    initgraph(&driver, &mode, "C:\\TURBOC3\\BGI");
    if (graphresult() != grOk)
    {
        printf("Graphics mode could not be started.\n");
        getch();
        return 1;
    }

    outtextxy(20, 20, "Press a key to stop the car");
    line(0, 314, getmaxx(), 314);

    /* Draw the car, wait, draw it again in black to remove it,
       and go on a few points further to the right */
    for (x = 0; x + CAR_WIDTH + STEP < getmaxx() && !kbhit();
         x += STEP)
    {
        drawCar(x, YELLOW);
        delay(50);
        drawCar(x, BLACK);
    }
    drawCar(x, YELLOW);

    getch();
    closegraph();
    return 0;
}

void drawCar(int x, int color)
{
    setcolor(color);

    rectangle(x, 250, x + CAR_WIDTH, 290);      /* body */
    line(x + 30, 250, x + 50, 215);             /* front window */
    line(x + 50, 215, x + 110, 215);            /* roof */
    line(x + 110, 215, x + 130, 250);           /* rear window */
    line(x + 80, 215, x + 80, 290);             /* door */
    circle(x + 35, 300, 13);                    /* wheels */
    circle(x + 125, 300, 13);
}
