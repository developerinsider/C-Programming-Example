/*******************************************************
 Statement - Snake game with score and arrow keys
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <graphics.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>
#include <dos.h>

#define CELL 20
#define COLUMNS 30
#define ROWS 20
#define EDGE_X 20
#define EDGE_Y 50
#define LONGEST 200

#define UP 72
#define DOWN 80
#define LEFT 75
#define RIGHT 77
#define ESCAPE 27

int x[LONGEST], y[LONGEST];     /* part 0 is the head */
int length = 4, score = 0;
int stepX = 1, stepY = 0;       /* the snake starts to the right */
int foodX, foodY;

void drawField(void);
void drawPart(int column, int row, int color);
void drawScore(void);
void placeFood(void);
int isSnake(int column, int row);
void turn(int key);
int move(void);

int main(void)
{
    int driver = DETECT, mode;
    int key = 0, pause;

    initgraph(&driver, &mode, "C:\\TURBOC3\\BGI");
    if (graphresult() != grOk)
    {
        printf("Graphics mode could not be started.\n");
        getch();
        return 1;
    }
    randomize();
    drawField();

    do
    {
        /* The game gets faster with every point */
        pause = 130 - score / 5;
        delay(pause > 60 ? pause : 60);

        /* An arrow key sends two codes: 0, and then its own */
        if (kbhit())
        {
            key = getch();
            if (key == 0)
                turn(getch());
        }
    } while (key != ESCAPE && move());

    settextstyle(DEFAULT_FONT, HORIZ_DIR, 3);
    settextjustify(CENTER_TEXT, CENTER_TEXT);
    setcolor(WHITE);
    outtextxy(320, 250, "Game over");
    delay(700);
    while (kbhit())
        getch();
    getch();
    closegraph();
    return 0;
}

void drawField(void)
{
    int i;

    setcolor(LIGHTGRAY);
    rectangle(EDGE_X - 2, EDGE_Y - 2, EDGE_X + COLUMNS * CELL + 1,
              EDGE_Y + ROWS * CELL + 1);
    for (i = 0; i < length; i++)
    {
        x[i] = 10 - i;
        y[i] = 10;
        drawPart(x[i], y[i], GREEN);
    }
    placeFood();
    drawScore();
}

/* The snake cannot turn back into itself */
void turn(int key)
{
    if ((key == UP || key == DOWN) && stepY == 0)
    {
        stepX = 0;
        stepY = key == UP ? -1 : 1;
    }
    else if ((key == LEFT || key == RIGHT) && stepX == 0)
    {
        stepX = key == LEFT ? -1 : 1;
        stepY = 0;
    }
}

/* Goes one step further. Returns 0 if the game is over. */
int move(void)
{
    int nextX = x[0] + stepX, nextY = y[0] + stepY;
    int eats = nextX == foodX && nextY == foodY;
    int i;

    if (nextX < 0 || nextX >= COLUMNS || nextY < 0 || nextY >= ROWS
        || isSnake(nextX, nextY))
        return 0;

    /* The last part disappears, but not when the snake eats.
       This is how it grows. */
    if (eats && length < LONGEST)
        length++;
    else
        drawPart(x[length - 1], y[length - 1], BLACK);

    /* Every part moves to the place of the one before it */
    for (i = length - 1; i > 0; i--)
    {
        x[i] = x[i - 1];
        y[i] = y[i - 1];
    }
    x[0] = nextX;
    y[0] = nextY;
    drawPart(x[1], y[1], GREEN);
    drawPart(x[0], y[0], YELLOW);

    if (eats)
    {
        score += 10;
        drawScore();
        placeFood();
    }
    return 1;
}

void drawPart(int column, int row, int color)
{
    int left = EDGE_X + column * CELL, top = EDGE_Y + row * CELL;

    setfillstyle(SOLID_FILL, color);
    bar(left + 1, top + 1, left + CELL - 2, top + CELL - 2);
}

void drawScore(void)
{
    char text[60];

    sprintf(text, "Score: %d    Arrow keys: turn    Esc: end", score);
    setfillstyle(SOLID_FILL, BLACK);
    bar(0, 15, getmaxx(), 35);
    setcolor(WHITE);
    outtextxy(EDGE_X, 22, text);
}

/* The food must not lie on the snake */
void placeFood(void)
{
    do
    {
        foodX = random(COLUMNS);
        foodY = random(ROWS);
    } while (isSnake(foodX, foodY));

    setcolor(LIGHTRED);
    setfillstyle(SOLID_FILL, LIGHTRED);
    fillellipse(EDGE_X + foodX * CELL + CELL / 2,
                EDGE_Y + foodY * CELL + CELL / 2, 7, 7);
}

int isSnake(int column, int row)
{
    int i;

    for (i = 0; i < length; i++)
        if (x[i] == column && y[i] == row)
            return 1;
    return 0;
}
