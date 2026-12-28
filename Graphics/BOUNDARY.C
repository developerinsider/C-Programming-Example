/*******************************************************
 Statement - Fill a shape with the boundary fill algorithm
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

/* W = the white border, B and G = spots in blue and green */
char *map[ROWS] =
{
    "........WWWW........WWWW........",
    "......WW....WWW..WWW....WW......",
    ".....W.........WW.........W.....",
    "....W......................W....",
    "...W........................W...",
    "...W........................W...",
    "...W......BB................W...",
    "...W......BB................W...",
    "...W................G.......W...",
    "...W...............GGG......W...",
    "....W...............G......W....",
    "....W......................W....",
    ".....W.......BB...........W.....",
    "......W......BB..........W......",
    "......W..................W......",
    ".......W................W.......",
    "........WW............WW........",
    "..........W..........W..........",
    "...........WW......WW...........",
    ".............WW..WW.............",
    "...............WW...............",
    "................................",
    "................................",
    "................................"
};

void drawMap(void);
void boundaryFill(int x, int y, int newColor, int border);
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
    boundaryFill(15, 10, RED, WHITE);

    getch();
    closegraph();
    return 0;
}

/* Paints everything up to the border */
void boundaryFill(int x, int y, int newColor, int border)
{
    int color = colorOf(x, y);

    if (color == border || color == newColor || color == -1)
        return;

    paint(x, y, newColor);
    delay(15);

    /* Now the same for the four neighbors */
    boundaryFill(x + 1, y, newColor, border);
    boundaryFill(x, y + 1, newColor, border);
    boundaryFill(x - 1, y, newColor, border);
    boundaryFill(x, y - 1, newColor, border);
}

void drawMap(void)
{
    int x, y;

    for (y = 0; y < ROWS; y++)
    {
        for (x = 0; x < COLUMNS; x++)
        {
            if (map[y][x] == 'W')
                paint(x, y, WHITE);
            if (map[y][x] == 'B')
                paint(x, y, LIGHTBLUE);
            if (map[y][x] == 'G')
                paint(x, y, LIGHTGREEN);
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
