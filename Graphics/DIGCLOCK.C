/*******************************************************
 Statement - Digital clock with seven bars for each digit
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <graphics.h>
#include <stdio.h>
#include <conio.h>
#include <dos.h>

#define TOP 175

/* The seven bars of a digit: left, top, right, bottom */
int part[7][4] =
{
    {14, 0, 56, 12},    {58, 14, 70, 57},  {58, 73, 70, 116},
    {14, 118, 56, 130}, {0, 73, 12, 116},  {0, 14, 12, 57},
    {14, 59, 56, 71}
};

/* Which bars are on: the top one counts 1, the next one 2,
   then 4, 8, 16, 32, and the middle one 64 */
int bars[10] = {63, 6, 91, 79, 102, 109, 125, 7, 127, 111};

int place[6] = {35, 125, 235, 325, 435, 525};

void drawDigit(int x, int digit);

int main(void)
{
    int driver = VGA, mode = VGAHI;
    int shown[6] = {-1, -1, -1, -1, -1, -1};
    int digit[6], i;
    struct time now;

    initgraph(&driver, &mode, "C:\\TURBOC3\\BGI");
    if (graphresult() != grOk)
    {
        printf("Graphics mode could not be started.\n");
        getch();
        return 1;
    }

    setcolor(LIGHTGRAY);
    rectangle(10, 140, 629, 340);
    outtextxy(235, 360, "Press a key to stop");
    setfillstyle(SOLID_FILL, LIGHTGREEN);
    for (i = 209; i <= 409; i = i + 200)
    {
        bar(i, TOP + 35, i + 12, TOP + 47);
        bar(i, TOP + 83, i + 12, TOP + 95);
    }

    while (!kbhit())
    {
        gettime(&now);
        digit[0] = now.ti_hour / 10;
        digit[1] = now.ti_hour % 10;
        digit[2] = now.ti_min / 10;
        digit[3] = now.ti_min % 10;
        digit[4] = now.ti_sec / 10;
        digit[5] = now.ti_sec % 10;

        /* Draw only what is different, so nothing flickers */
        for (i = 0; i < 6; i++)
        {
            if (digit[i] != shown[i])
            {
                drawDigit(place[i], digit[i]);
                shown[i] = digit[i];
            }
        }
        delay(50);
    }

    getch();
    closegraph();
    return 0;
}

void drawDigit(int x, int digit)
{
    int i;

    for (i = 0; i < 7; i++)
    {
        /* Is bar number i on? If not, it becomes black */
        setfillstyle(SOLID_FILL,
                     bars[digit] >> i & 1 ? LIGHTGREEN : BLACK);
        bar(x + part[i][0], TOP + part[i][1],
            x + part[i][2], TOP + part[i][3]);
    }
}
