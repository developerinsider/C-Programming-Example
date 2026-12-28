/*******************************************************
 Statement - Fill an area with the flood fill algorithm
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <graphics.h>
#include <stdio.h>
#include <conio.h>
#include <dos.h>

#define CELL 20
#define COLUMNS 32
#define ROWS 24

/* T = trees, S = sand, R = rocks, . = dry ground */
char *map[ROWS] =
{
    "TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT",
    "TTTTTTSSSSSSSTTTTTTTTTTTTTTTTTTT",
    "TTTTSS.......SSTTTTTTTRRRRRTTTTT",
    "TTTS...........SSTTTRR.....RRTTT",
    "TTS..............SRR.........RTT",
    "TTS..........................RTT",
    "TS.......TTT..................RT",
    "TS......TTTTT.................RT",
    "TS......TTTTT.....RR..........RT",
    "TS.......TTT.....RRRR........RTT",
    "TTS...............RR........RTTT",
    "TTS........................RTTTT",
    "TTTS.....................SSTTTTT",
    "TTTTS...................STTTTTTT",
    "TTTTTS.......SSSSS......STTTTTTT",
    "TTTTTTSSS...STTTTTS......STTTTTT",
    "TTTTTTTTTSSSTTTTTTTS.....STTTTTT",
    "TTTTTTTTTTTTTTTTTTTTS....STTTTTT",
    "TTTTSSSSSTTTTTTTTTTTTSSSSTTTTTTT",
    "TTTS.....STTTTTTTTTTTTTTTTTTTTTT",
    "TTS.......STTTTTTTTTTTTTTTTTTTTT",
    "TTTS.....STTTTTTTTTTTTTTTTTTTTTT",
    "TTTTSSSSSTTTTTTTTTTTTTTTTTTTTTTT",
    "TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT"
};

int queueX[COLUMNS * ROWS], queueY[COLUMNS * ROWS];

void drawMap(void);
void floodFill(int x, int y, int newColor);
void paint(int x, int y, int color);
int colorOf(int x, int y);

int main(void)
{
    int driver = VGA, mode = VGAHI;

    initgraph(&driver, &mode, "C:\\TURBOC3\\BGI");
    if (graphresult() != grOk)
    {
        printf("Graphics mode could not be started.\n");
        getch();
        return 1;
    }

    drawMap();
    delay(500);

    /* The water comes in here */
    floodFill(4, 6, LIGHTBLUE);

    getch();
    closegraph();
    return 0;
}

/* Paints all connected cells that have the same color as the
   first one */
void floodFill(int x, int y, int newColor)
{
    int stepX[4] = {1, 0, -1, 0};
    int stepY[4] = {0, 1, 0, -1};
    int oldColor = colorOf(x, y);
    int first = 0, last = 0, i, nextX, nextY;

    if (oldColor == newColor)
        return;

    paint(x, y, newColor);
    queueX[last] = x;
    queueY[last] = y;
    last++;

    while (first < last)
    {
        /* Take the next cell out of the queue */
        x = queueX[first];
        y = queueY[first];
        first++;

        /* Its neighbors on the right, below, left and above */
        for (i = 0; i < 4; i++)
        {
            nextX = x + stepX[i];
            nextY = y + stepY[i];
            if (colorOf(nextX, nextY) == oldColor)
            {
                paint(nextX, nextY, newColor);
                queueX[last] = nextX;
                queueY[last] = nextY;
                last++;
            }
        }
        delay(12);
    }
}

void drawMap(void)
{
    int x, y, color;

    for (y = 0; y < ROWS; y++)
    {
        for (x = 0; x < COLUMNS; x++)
        {
            switch (map[y][x])
            {
                case 'T': color = GREEN; break;
                case 'S': color = YELLOW; break;
                case 'R': color = LIGHTGRAY; break;
                default:  color = BROWN;
            }
            paint(x, y, color);
        }
    }
}

/* A cell is one large point with 20 x 20 real points */
void paint(int x, int y, int color)
{
    setfillstyle(SOLID_FILL, color);
    bar(x * CELL, y * CELL, x * CELL + 18, y * CELL + 18);
}

int colorOf(int x, int y)
{
    if (x < 0 || y < 0 || x >= COLUMNS || y >= ROWS)
        return -1;      /* outside of the picture */
    return getpixel(x * CELL + 9, y * CELL + 9);
}
