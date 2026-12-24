/*******************************************************
 Statement - Get input from the user:
             a word, an integer, a decimal number and a letter
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    char name[30];
    int age;
    float height;
    char grade;
    clrscr();

    printf("Enter your first name: ");
    scanf("%29s", name);

    printf("Enter your age: ");
    scanf("%d", &age);

    printf("Enter your height in meters: ");
    scanf("%f", &height);

    /* The space before %c skips the Enter key typed before */
    printf("Enter your grade: ");
    scanf(" %c", &grade);

    printf("\nName  : %s\n", name);
    printf("Age   : %d\n", age);
    printf("Height: %.2f\n", height);
    printf("Grade : %c\n", grade);

    getch();
    return 0;
}

/*
Output

Enter your first name: Asha
Enter your age: 21
Enter your height in meters: 1.65
Enter your grade: A

Name  : Asha
Age   : 21
Height: 1.65
Grade : A
*/
