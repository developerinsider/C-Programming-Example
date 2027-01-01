/*******************************************************
 Statement - Cut lines at a window with the
             midpoint subdivision algorithm
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <graphics.h>
#include <stdio.h>
#include <conio.h>
#include <dos.h>

/* The window */
#define X1 200
#define X2 440
#define Y1 130
#define Y2 310

/* The four bits of a code */
#define LEFT 1
#define RIGHT 2
#define BELOW 4
#define ABOVE 8

#define LINES 5

/* The two ends of each line: x, y, x, y */
int ends[LINES][4] =
{
    {330, 280, 420, 220}, {60, 60, 150, 290},
    {100, 240, 330, 160}, {120, 370, 560, 80},
    {380, 400, 600, 250}
};

int cuts;

int codeOf(int x, int y);
int clip(int x1, int y1, int x2, int y2);

int main(void)
{
    int driver = VGA, mode = VGAHI;
    int i, visible;
    char text[60];

    initgraph(&driver, &mode, "C:\\TURBOC3\\BGI");
    if (graphresult() != grOk)
    {
        printf("Graphics mode could not be started.\n");
        getch();
        return 1;
    }

    rectangle(X1, Y1, X2, Y2);
    setfillstyle(SOLID_FILL, BLACK);
    for (i = 0; i < LINES; i++)
    {
        bar(0, 430, 639, 460);    /* erase the old text */
        setcolor(LIGHTRED);
        line(ends[i][0], ends[i][1], ends[i][2], ends[i][3]);
        delay(800);

        cuts = 0;
        visible = clip(ends[i][0], ends[i][1], ends[i][2],
                       ends[i][3]);

        setcolor(WHITE);
        sprintf(text, "Line %d, cuts: %d, %s", i + 1, cuts,
                visible ? "yellow part visible"
                        : "nothing visible");
        outtextxy(200, 440, text);
        delay(1200);
    }

    getch();
    closegraph();
    return 0;
}

/* Says on which side of the window a point lies. 0 = inside */
int codeOf(int x, int y)
{
    int code = 0;

    if (x < X1)
        code = code | LEFT;
    if (x > X2)
        code = code | RIGHT;
    if (y > Y2)
        code = code | BELOW;
    if (y < Y1)
        code = code | ABOVE;
    return code;
}

/* Cuts the line in the middle until each piece is clearly
   inside or outside. Returns 1 if something is visible. */
int clip(int x1, int y1, int x2, int y2)
{
    int first = codeOf(x1, y1), second = codeOf(x2, y2);
    int x = (x1 + x2) / 2, y = (y1 + y2) / 2, left, right;

    if ((first & second) != 0)
        return 0;               /* both are on the same side */

    if ((first | second) == 0)
    {
        setcolor(YELLOW);       /* completely inside */
        setlinestyle(SOLID_LINE, 0, THICK_WIDTH);
        line(x1, y1, x2, y2);
        setlinestyle(SOLID_LINE, 0, NORM_WIDTH);
        delay(150);
        return 1;
    }

    if ((x == x1 && y == y1) || (x == x2 && y == y2))
        return 0;               /* too short to cut again */

    cuts++;
    setcolor(WHITE);
    circle(x, y, 4);
    delay(150);
    left = clip(x1, y1, x, y);
    right = clip(x, y, x2, y2);
    return left || right;
}
