/*******************************************************
 Statement - Draw lines in graphics mode
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <graphics.h>
#include <stdio.h>
#include <conio.h>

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

    /* line(x1, y1, x2, y2)
       x counts from the left, y counts from the top */
    setcolor(YELLOW);
    line(150, 120, 490, 360);

    setcolor(LIGHTCYAN);
    line(150, 360, 490, 120);

    setcolor(WHITE);
    outtextxy(115, 105, "(150, 120)");
    outtextxy(465, 370, "(490, 360)");

    /* Wait first, then leave graphics mode */
    getch();
    closegraph();
    return 0;
}
