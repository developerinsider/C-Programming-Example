/*******************************************************
 Statement - Pong against the computer
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <graphics.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>
#include <dos.h>

#define BALL 10
#define WIDTH 10
#define HEIGHT 70
#define TOP 40
#define BOTTOM 470
#define LEFT_X 20
#define RIGHT_X 610
#define GOAL 5

#define UP 72
#define DOWN 80
#define ESCAPE 27

int ballX, ballY, stepX, stepY;
int leftY = 220, rightY = 220;      /* the top of each bat */
int you = 0, computer = 0;

void serve(int direction);
void drawBat(int x, int y, int color);
void drawBall(int color);
void showScore(void);
int moveBat(int y, int way);
void moveBall(void);

int main(void)
{
    int driver = VGA, mode = VGAHI;
    int key = 0, middle;

    initgraph(&driver, &mode, "C:\\TURBOC3\\BGI");
    if (graphresult() != grOk)
    {
        printf("Graphics mode could not be started.\n");
        getch();
        return 1;
    }
    randomize();
    line(0, TOP - 2, 639, TOP - 2);
    line(0, BOTTOM + 2, 639, BOTTOM + 2);
    drawBat(LEFT_X, leftY, YELLOW);
    drawBat(RIGHT_X, rightY, LIGHTCYAN);
    showScore();
    serve(1);

    while (key != ESCAPE && you < GOAL && computer < GOAL)
    {
        delay(20);
        key = kbhit() ? getch() : 1;
        if (key == 0)    /* an arrow key sends a second code */
        {
            key = getch();
            drawBat(LEFT_X, leftY, BLACK);
            if (key == UP)
                leftY = moveBat(leftY, -24);
            if (key == DOWN)
                leftY = moveBat(leftY, 24);
            drawBat(LEFT_X, leftY, YELLOW);
        }

        /* The computer follows the ball, but it is slower */
        middle = rightY + HEIGHT / 2;
        if (stepX > 0 && abs(ballY - middle) > 12)
        {
            drawBat(RIGHT_X, rightY, BLACK);
            rightY = moveBat(rightY, ballY > middle ? 4 : -4);
            drawBat(RIGHT_X, rightY, LIGHTCYAN);
        }
        moveBall();
    }

    settextstyle(DEFAULT_FONT, HORIZ_DIR, 3);
    outtextxy(215, 220, you == GOAL ? "You win!" : "Game over");
    getch();
    closegraph();
    return 0;
}

/* The ball starts in the middle of the field */
void serve(int direction)
{
    ballX = 315;
    ballY = 150 + random(200);
    stepX = 6 * direction;
    stepY = random(2) ? 4 : -4;
}

/* A bat never leaves the field */
int moveBat(int y, int way)
{
    y = y + way;
    if (y < TOP)
        y = TOP;
    if (y > BOTTOM - HEIGHT)
        y = BOTTOM - HEIGHT;
    return y;
}

void moveBall(void)
{
    drawBall(BLACK);
    ballX = ballX + stepX;
    ballY = ballY + stepY;

    /* The upper and lower wall */
    if (ballY <= TOP || ballY + BALL >= BOTTOM)
    {
        stepY = -stepY;
        ballY = ballY + stepY;
    }

    /* A bat sends the ball back. Near its end, the ball gets
       a steeper way. */
    if (stepX < 0 && ballX <= LEFT_X + WIDTH && ballX >= LEFT_X &&
        ballY + BALL >= leftY && ballY <= leftY + HEIGHT)
    {
        stepX = -stepX;
        ballX = LEFT_X + WIDTH + 1;
        stepY = (ballY + BALL / 2 - leftY - HEIGHT / 2) / 5;
    }
    if (stepX > 0 && ballX + BALL >= RIGHT_X && ballX <= RIGHT_X &&
        ballY + BALL >= rightY && ballY <= rightY + HEIGHT)
    {
        stepX = -stepX;
        ballX = RIGHT_X - BALL - 1;
        stepY = (ballY + BALL / 2 - rightY - HEIGHT / 2) / 5;
    }

    if (ballX < 0 || ballX + BALL > 639)
    {
        if (ballX < 0)
            computer++;
        else
            you++;
        showScore();
        serve(ballX < 0 ? -1 : 1);
    }
    drawBall(WHITE);
}

void drawBat(int x, int y, int color)
{
    setfillstyle(SOLID_FILL, color);
    bar(x, y, x + WIDTH, y + HEIGHT);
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
    bar(0, 0, 639, TOP - 4);
    sprintf(text, "You %d : %d Computer      Arrow up, down   Esc",
            you, computer);
    outtextxy(140, 15, text);
}
