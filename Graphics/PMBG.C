/*******************************************************
 Statement - Game: a button that runs away from the mouse
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <graphics.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>
#include <dos.h>

#define WIDTH 100
#define HEIGHT 30

int startMouse(void);
void showMouse(int visible);
void readMouse(int *x, int *y);
int isNear(int x, int y, int left, int top);
void drawButton(int left, int top, int color);

int main(void)
{
    int driver = DETECT, mode;
    int x, y, left = 100, top = 150, escapes = 0;
    char text[30];

    initgraph(&driver, &mode, "C:\\TURBOC3\\BGI");
    if (graphresult() != grOk || !startMouse())
    {
        printf("This game needs graphics mode and a mouse.\n");
        getch();
        return 1;
    }
    randomize();

    outtextxy(20, 20, "Try to press the button. Any key ends it.");
    drawButton(left, top, CYAN);
    showMouse(1);

    while (!kbhit())
    {
        readMouse(&x, &y);
        if (!isNear(x, y, left, top))
            continue;

        /* Hide the pointer while we draw, or it leaves marks */
        showMouse(0);
        drawButton(left, top, BLACK);

        /* Jump to a place that is not under the pointer */
        do
        {
            left = random(getmaxx() - WIDTH);
            top = 60 + random(getmaxy() - HEIGHT - 60);
        } while (isNear(x, y, left, top));

        drawButton(left, top, CYAN);
        escapes++;
        sprintf(text, "Escapes: %d", escapes);
        setfillstyle(SOLID_FILL, BLACK);
        bar(500, 20, 639, 30);
        outtextxy(500, 20, text);
        showMouse(1);
    }

    getch();
    closegraph();
    return 0;
}

/* Interrupt 33h talks to the mouse. Function 0 starts it. */
int startMouse(void)
{
    union REGS in, out;

    in.x.ax = 0;
    int86(0x33, &in, &out);
    return out.x.ax != 0;
}

/* Function 1 shows the pointer, function 2 hides it */
void showMouse(int visible)
{
    union REGS in, out;

    in.x.ax = visible ? 1 : 2;
    int86(0x33, &in, &out);
}

/* Function 3 returns the position in CX and DX */
void readMouse(int *x, int *y)
{
    union REGS in, out;

    in.x.ax = 3;
    int86(0x33, &in, &out);
    *x = out.x.cx;
    *y = out.x.dx;
}

int isNear(int x, int y, int left, int top)
{
    return x > left - 10 && x < left + WIDTH + 10
        && y > top - 10 && y < top + HEIGHT + 10;
}

void drawButton(int left, int top, int color)
{
    setfillstyle(SOLID_FILL, color);
    bar(left, top, left + WIDTH, top + HEIGHT);
    setcolor(BLACK);
    outtextxy(left + 18, top + 11, "Press me");
    setcolor(WHITE);
}
