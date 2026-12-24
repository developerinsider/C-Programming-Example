/*******************************************************
 Statement - Show a countdown in graphics mode
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <graphics.h>
#include <stdio.h>
#include <conio.h>
#include <dos.h>

int main(void)
{
    int driver = DETECT, mode;
    int second, middleX, middleY;
    char text[4];

    initgraph(&driver, &mode, "C:\\TURBOC3\\BGI");
    if (graphresult() != grOk)
    {
        printf("Graphics mode could not be started.\n");
        getch();
        return 1;
    }

    middleX = getmaxx() / 2;
    middleY = getmaxy() / 2;
    settextjustify(CENTER_TEXT, CENTER_TEXT);

    /* 10 is the largest size of the default font */
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 10);
    setcolor(LIGHTRED);

    for (second = 10; second > 0; second--)
    {
        /* outtextxy prints only text, so make a text first */
        sprintf(text, "%d", second);

        cleardevice();
        outtextxy(middleX, middleY, text);
        delay(1000);
    }

    cleardevice();
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 4);
    setcolor(WHITE);
    outtextxy(middleX, middleY, "Time is up!");

    getch();
    closegraph();
    return 0;
}
