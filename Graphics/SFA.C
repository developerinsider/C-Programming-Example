/*******************************************************
 Statement - Animate a smiling face
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <graphics.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>
#include <dos.h>

#define SIZE 60

void drawFace(int x, int y);

int main(void)
{
    int driver = DETECT, mode;
    int x = 0, y = 0;
    void *picture;

    initgraph(&driver, &mode, "C:\\TURBOC3\\BGI");
    if (graphresult() != grOk)
    {
        printf("Graphics mode could not be started.\n");
        getch();
        return 1;
    }
    randomize();

    /* Draw the face once and keep a copy of it in memory */
    drawFace(SIZE / 2, SIZE / 2);
    picture = malloc(imagesize(0, 0, SIZE, SIZE));
    if (picture == NULL)
    {
        closegraph();
        printf("Not enough memory.\n");
        getch();
        return 1;
    }
    getimage(0, 0, SIZE, SIZE, picture);

    while (!kbhit())
    {
        delay(400);

        /* XOR_PUT draws the picture the first time
           and removes it the second time */
        putimage(x, y, picture, XOR_PUT);
        x = random(getmaxx() - SIZE);
        y = random(getmaxy() - SIZE);
        putimage(x, y, picture, XOR_PUT);
    }

    getch();
    free(picture);
    closegraph();
    return 0;
}

void drawFace(int x, int y)
{
    setcolor(YELLOW);
    setfillstyle(SOLID_FILL, YELLOW);
    fillellipse(x, y, 28, 28);

    setcolor(BLACK);
    setfillstyle(SOLID_FILL, BLACK);
    fillellipse(x - 10, y - 9, 3, 6);
    fillellipse(x + 10, y - 9, 3, 6);

    /* The mouth is a part of an ellipse, from 200 to 340 degrees */
    setlinestyle(SOLID_LINE, 0, THICK_WIDTH);
    ellipse(x, y + 2, 200, 340, 17, 14);
    setlinestyle(SOLID_LINE, 0, NORM_WIDTH);
}
