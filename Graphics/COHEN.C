/*******************************************************
 Statement - Cut lines at a window with the algorithm of
             Cohen and Sutherland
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

#define LINES 6

/* The two ends of each line: x, y, x, y */
double ends[LINES][4] =
{
    {330, 280, 420, 220}, {60, 60, 150, 290},
    {120, 230, 330, 160}, {150, 330, 520, 90},
    {290, 40, 350, 390}, {380, 370, 560, 250}
};

int codeOf(double x, double y);
int clip(double end[4]);
void drawWindow(void);
void showCodes(int number, int first, int second);

int main(void)
{
    int driver = VGA, mode = VGAHI;
    int i;

    initgraph(&driver, &mode, "C:\\TURBOC3\\BGI");
    if (graphresult() != grOk)
    {
        printf("Graphics mode could not be started.\n");
        getch();
        return 1;
    }

    drawWindow();
    for (i = 0; i < LINES; i++)
    {
        showCodes(i + 1, codeOf(ends[i][0], ends[i][1]),
                  codeOf(ends[i][2], ends[i][3]));
        setcolor(LIGHTRED);
        line(ends[i][0], ends[i][1], ends[i][2], ends[i][3]);
        delay(1200);

        if (clip(ends[i]))
        {
            setcolor(YELLOW);
            setlinestyle(SOLID_LINE, 0, THICK_WIDTH);
            line(ends[i][0], ends[i][1], ends[i][2], ends[i][3]);
            setlinestyle(SOLID_LINE, 0, NORM_WIDTH);
            outtextxy(430, 440, "yellow part visible");
        }
        else
        {
            setcolor(LIGHTRED);
            outtextxy(430, 440, "nothing visible");
        }
        delay(1200);
    }

    getch();
    closegraph();
    return 0;
}

/* Says on which side of the window a point lies. 0 = inside */
int codeOf(double x, double y)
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

/* Cuts the line. Returns 0 if nothing of it is visible */
int clip(double end[4])
{
    double x, y, dx, dy;
    int first, second, out;

    while (1)
    {
        first = codeOf(end[0], end[1]);
        second = codeOf(end[2], end[3]);

        if ((first | second) == 0)
            return 1;           /* both ends are inside */
        if ((first & second) != 0)
            return 0;           /* both are on the same side */

        /* Move an end that is outside to the edge */
        out = first != 0 ? first : second;
        dx = end[2] - end[0];
        dy = end[3] - end[1];
        if (out & (ABOVE | BELOW))
        {
            y = out & ABOVE ? Y1 : Y2;
            x = end[0] + dx * (y - end[1]) / dy;
        }
        else
        {
            x = out & LEFT ? X1 : X2;
            y = end[1] + dy * (x - end[0]) / dx;
        }

        if (out == first)
        {
            end[0] = x;
            end[1] = y;
        }
        else
        {
            end[2] = x;
            end[3] = y;
        }
    }
}

/* The window and the codes of the nine areas */
void drawWindow(void)
{
    setcolor(DARKGRAY);
    line(X1, 0, X1, 420);
    line(X2, 0, X2, 420);
    line(0, Y1, 639, Y1);
    line(0, Y2, 639, Y2);
    outtextxy(10, 10, "1001");
    outtextxy(210, 10, "1000");
    outtextxy(595, 10, "1010");
    outtextxy(10, 140, "0001");
    outtextxy(210, 140, "0000");
    outtextxy(595, 140, "0010");
    outtextxy(10, 320, "0101");
    outtextxy(210, 320, "0100");
    outtextxy(595, 320, "0110");
    setcolor(WHITE);
    rectangle(X1, Y1, X2, Y2);
}

void showCodes(int number, int first, int second)
{
    char text[60];
    char bits[2][5];
    int i;

    /* Each code as four digits, for example 0110 */
    for (i = 0; i < 4; i++)
    {
        bits[0][i] = first & (8 >> i) ? '1' : '0';
        bits[1][i] = second & (8 >> i) ? '1' : '0';
    }
    bits[0][4] = bits[1][4] = '\0';

    setfillstyle(SOLID_FILL, BLACK);
    bar(0, 430, 639, 460);
    setcolor(WHITE);
    sprintf(text, "Line %d from %s to %s", number, bits[0],
            bits[1]);
    outtextxy(150, 440, text);
}
