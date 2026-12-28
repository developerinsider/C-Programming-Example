/*******************************************************
 Statement - Draw a Bezier curve with four points
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <graphics.h>
#include <stdio.h>
#include <conio.h>
#include <dos.h>

#define STEPS 60

/* The four control points, x and y */
int control[4][2] = {{70, 300}, {160, 50}, {470, 40}, {570, 280}};

int curve[STEPS + 1][2];

void drawPicture(int step);

int main(void)
{
    int driver = VGA, mode = VGAMED;
    int step = 0, page = 0;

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
        drawPicture(step);
        setvisualpage(page);
        page = 1 - page;

        delay(step == STEPS ? 1500 : 30);
        step = (step + 1) % (STEPS + 1);
    }

    getch();
    closegraph();
    return 0;
}

void drawPicture(int step)
{
    int color[4] = {WHITE, LIGHTCYAN, GREEN, DARKGRAY};
    double x[4], y[4];
    double t = (double) step / STEPS;
    int i, count;
    char text[20];

    for (i = 0; i < 4; i++)
    {
        x[i] = control[i][0];
        y[i] = control[i][1];
    }

    /* 3 lines, then 2 lines, then 1 line */
    for (count = 3; count > 0; count--)
    {
        setcolor(color[count]);
        for (i = 0; i < count; i++)
            line(x[i], y[i], x[i + 1], y[i + 1]);

        /* Each point goes the part t of the way to the next */
        for (i = 0; i < count; i++)
        {
            x[i] = x[i] + (x[i + 1] - x[i]) * t;
            y[i] = y[i] + (y[i + 1] - y[i]) * t;
        }
    }

    /* The last point that is left lies on the curve */
    curve[step][0] = x[0];
    curve[step][1] = y[0];

    setcolor(YELLOW);
    setlinestyle(SOLID_LINE, 0, THICK_WIDTH);
    for (i = 1; i <= step; i++)
        line(curve[i - 1][0], curve[i - 1][1],
             curve[i][0], curve[i][1]);
    setlinestyle(SOLID_LINE, 0, NORM_WIDTH);

    setfillstyle(SOLID_FILL, LIGHTRED);
    setcolor(LIGHTRED);
    for (i = 0; i < 4; i++)
        fillellipse(control[i][0], control[i][1], 5, 4);
    setfillstyle(SOLID_FILL, WHITE);
    fillellipse(curve[step][0], curve[step][1], 6, 5);

    setcolor(WHITE);
    sprintf(text, "t = %.2f", t);
    outtextxy(290, 325, text);
}
