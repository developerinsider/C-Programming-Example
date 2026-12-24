/*******************************************************
 Statement - Simulate a traffic light
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <graphics.h>
#include <stdio.h>
#include <conio.h>
#include <dos.h>

void showLight(int active, char *text);
void lamp(int y, int color, int isOn);
void waitSeconds(int seconds);

int main(void)
{
    int driver = DETECT, mode;

    initgraph(&driver, &mode, "C:\\TURBOC3\\BGI");
    if (graphresult() != grOk)
    {
        printf("Graphics mode could not be started.\n");
        getch();
        return 1;
    }

    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);

    while (!kbhit())
    {
        showLight(1, "STOP");
        waitSeconds(3);
        showLight(2, "READY");
        waitSeconds(1);
        showLight(3, "GO");
        waitSeconds(3);
    }

    getch();
    closegraph();
    return 0;
}

/* 1 is red, 2 is yellow, 3 is green */
void showLight(int active, char *text)
{
    cleardevice();
    outtextxy(20, 20, "Press a key to stop");

    rectangle(270, 90, 370, 390);
    lamp(140, LIGHTRED, active == 1);
    lamp(240, YELLOW, active == 2);
    lamp(340, LIGHTGREEN, active == 3);

    outtextxy(400, 45 + active * 100 - 12, text);
}

void lamp(int y, int color, int isOn)
{
    setcolor(DARKGRAY);
    setfillstyle(SOLID_FILL, isOn ? color : BLACK);
    fillellipse(320, y, 38, 38);
    setcolor(WHITE);
}

/* Waits in small steps, so that a key ends it at once */
void waitSeconds(int seconds)
{
    int i;

    for (i = 0; i < seconds * 10 && !kbhit(); i++)
        delay(100);
}
