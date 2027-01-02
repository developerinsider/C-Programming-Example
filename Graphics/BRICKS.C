/*******************************************************
 Statement - Brick breaker: a game like Breakout
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <graphics.h>
#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <dos.h>

#define COLUMNS 10
#define ROWS 5
#define BRICK_W 64
#define BRICK_H 22
#define TOP 60
#define BALL 10
#define BAT 90
#define BAT_Y 450

#define LEFT 75
#define RIGHT 77
#define ESCAPE 27

char brick[ROWS][COLUMNS];
int left = ROWS * COLUMNS, lives = 3;
int ballX = 300, ballY = 400, stepX = 4, stepY = -5;
int batX = 275;

void drawBrick(int row, int column, int color);
void drawBat(int color);
void drawBall(int color);
void showScore(void);
int hitBrick(int x, int y);
void moveBall(void);

int main(void)
{
    int driver = VGA, mode = VGAHI;
    int color[ROWS] = {LIGHTRED, BROWN, YELLOW, LIGHTGREEN,
                       LIGHTCYAN};
    int row, column, key = 0;

    initgraph(&driver, &mode, "C:\\TURBOC3\\BGI");
    if (graphresult() != grOk)
    {
        printf("Graphics mode could not be started.\n");
        getch();
        return 1;
    }
    for (row = 0; row < ROWS; row++)
    {
        for (column = 0; column < COLUMNS; column++)
        {
            brick[row][column] = 1;
            drawBrick(row, column, color[row]);
        }
    }
    drawBat(WHITE);
    showScore();

    while (key != ESCAPE && lives > 0 && left > 0)
    {
        delay(20);
        key = kbhit() ? getch() : 1;
        if (key == 0)    /* an arrow key sends a second code */
        {
            key = getch();
            drawBat(BLACK);
            if (key == LEFT)
                batX = batX > 30 ? batX - 30 : 0;
            if (key == RIGHT)
                batX = batX < 609 - BAT ? batX + 30 : 639 - BAT;
            drawBat(WHITE);
        }
        moveBall();
    }

    settextstyle(DEFAULT_FONT, HORIZ_DIR, 3);
    outtextxy(215, 260, left == 0 ? "You win!" : "Game over");
    getch();
    closegraph();
    return 0;
}

/* Removes the brick at this point. Returns 1 if there was one */
int hitBrick(int x, int y)
{
    int row = (y - TOP) / BRICK_H, column = x / BRICK_W;

    if (y < TOP || row >= ROWS || column < 0 || column >= COLUMNS)
        return 0;
    if (!brick[row][column])
        return 0;
    brick[row][column] = 0;
    drawBrick(row, column, BLACK);
    left--;
    showScore();
    return 1;
}

void moveBall(void)
{
    int front;

    drawBall(BLACK);

    /* First sideways, then up or down. So the program knows
       which side of a brick was hit. */
    ballX = ballX + stepX;
    front = stepX > 0 ? ballX + BALL : ballX;
    if (ballX < 0 || ballX + BALL > 639 ||
        hitBrick(front, ballY) || hitBrick(front, ballY + BALL))
    {
        ballX = ballX - stepX;
        stepX = -stepX;
    }
    ballY = ballY + stepY;
    front = stepY > 0 ? ballY + BALL : ballY;
    if (ballY < 40 ||
        hitBrick(ballX, front) || hitBrick(ballX + BALL, front))
    {
        ballY = ballY - stepY;
        stepY = -stepY;
    }

    /* The bat. The ball flies to the side where it was hit. */
    if (stepY > 0 && ballY + BALL >= BAT_Y && ballY < BAT_Y &&
        ballX + BALL >= batX && ballX <= batX + BAT)
    {
        stepY = -stepY;
        ballY = BAT_Y - BALL - 1;
        stepX = (ballX + BALL / 2 - batX - BAT / 2) / 7;
        if (stepX == 0)
            stepX = 1;       /* never straight up and down */
    }

    if (ballY > 479)
    {
        lives--;
        showScore();
        ballX = batX + BAT / 2;
        ballY = 400;
        stepX = 3;
        stepY = -5;
    }
    drawBall(YELLOW);
}

void drawBrick(int row, int column, int color)
{
    int x = column * BRICK_W, y = TOP + row * BRICK_H;

    setfillstyle(SOLID_FILL, color);
    bar(x + 1, y + 1, x + BRICK_W - 2, y + BRICK_H - 2);
}

void drawBat(int color)
{
    setfillstyle(SOLID_FILL, color);
    bar(batX, BAT_Y, batX + BAT, BAT_Y + 10);
}

void drawBall(int color)
{
    setfillstyle(SOLID_FILL, color);
    bar(ballX, ballY, ballX + BALL, ballY + BALL);
}

void showScore(void)
{
    char text[60];

    setfillstyle(SOLID_FILL, BLACK);
    bar(0, 0, 639, 30);
    sprintf(text, "Bricks: %d    Lives: %d    Arrow keys   Esc",
            left, lives);
    outtextxy(20, 12, text);
}
