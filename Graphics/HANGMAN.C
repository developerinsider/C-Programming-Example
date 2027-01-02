/*******************************************************
 Statement - Hangman: guess the word letter by letter
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <graphics.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <conio.h>
#include <dos.h>

#define WORDS 10
#define MISTAKES 6
#define ESCAPE 27
#define ENTER 13

char *words[WORDS] =
{
    "POINTER", "COMPILER", "FUNCTION", "ARRAY", "STRUCTURE",
    "RECURSION", "VARIABLE", "KEYBOARD", "GRAPHICS", "MEMORY"
};

void drawPart(int number);
int showWord(char *word, char *used);
void say(char *text);
int guess(char *word);

int main(void)
{
    int driver = VGA, mode = VGAHI;
    int key;

    initgraph(&driver, &mode, "C:\\TURBOC3\\BGI");
    if (graphresult() != grOk)
    {
        printf("Graphics mode could not be started.\n");
        getch();
        return 1;
    }
    randomize();

    do
    {
        key = guess(words[random(WORDS)]);
        while (key != ENTER && key != ESCAPE)
            key = getch();
    } while (key == ENTER);

    closegraph();
    return 0;
}

/* One game. Returns Esc if the player gives up */
int guess(char *word)
{
    char used[27] = "";
    int mistakes = 0, count = 0, key;

    cleardevice();
    drawPart(0);
    showWord(word, used);
    say("Press a letter");

    while (mistakes < MISTAKES)
    {
        key = toupper(getch());
        if (key == ESCAPE)
            return ESCAPE;
        if (key < 'A' || key > 'Z' || strchr(used, key) != NULL)
            continue;    /* no letter, or a letter again */

        used[count++] = key;
        used[count] = '\0';
        if (strchr(word, key) == NULL)
            drawPart(++mistakes);
        if (showWord(word, used))
        {
            say("You have it! Enter: next word  Esc: end");
            delay(500);
            return 0;
        }
        delay(500);
    }

    showWord(word, "ABCDEFGHIJKLMNOPQRSTUVWXYZ");
    say("Too many mistakes. Enter: next word  Esc: end");
    delay(500);
    return 0;
}

/* Shows the letters that are known. Returns 1 if all are */
int showWord(char *word, char *used)
{
    char text[40] = "";
    int i, complete = 1;

    for (i = 0; word[i] != '\0'; i++)
    {
        if (strchr(used, word[i]) != NULL)
            text[2 * i] = word[i];
        else
        {
            text[2 * i] = '_';
            complete = 0;
        }
        text[2 * i + 1] = ' ';
        text[2 * i + 2] = '\0';
    }

    setfillstyle(SOLID_FILL, BLACK);
    bar(270, 180, 639, 300);
    setcolor(YELLOW);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
    outtextxy(280, 190, text);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
    setcolor(LIGHTGRAY);
    if (strlen(used) < 26)
        outtextxy(280, 260, used);
    return complete;
}

void say(char *text)
{
    setfillstyle(SOLID_FILL, BLACK);
    bar(0, 420, 639, 450);
    setcolor(WHITE);
    outtextxy(60, 430, text);
}

/* 0 is the gallows, 1 to 6 are the parts of the man */
void drawPart(int number)
{
    setlinestyle(SOLID_LINE, 0, THICK_WIDTH);
    setcolor(number ? LIGHTRED : LIGHTGRAY);
    switch (number)
    {
        case 0:
            line(40, 380, 200, 380);
            line(70, 380, 70, 80);
            line(70, 80, 180, 80);
            line(180, 80, 180, 120);
            break;
        case 1:
            circle(180, 146, 26);
            break;
        case 2:
            line(180, 172, 180, 270);
            break;
        case 3:
            line(180, 190, 140, 235);
            break;
        case 4:
            line(180, 190, 220, 235);
            break;
        case 5:
            line(180, 270, 145, 335);
            break;
        case 6:
            line(180, 270, 215, 335);
            break;
    }
}
