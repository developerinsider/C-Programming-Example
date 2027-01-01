/*******************************************************
 Statement - Write numbers to a text file with fprintf
             and read them with fscanf
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    FILE *file;
    char name[20];
    int count, marks, i, students = 0;
    long sum = 0;
    clrscr();

    printf("How many students? ");
    scanf("%d", &count);

    file = fopen("MARKS.TXT", "w");
    if (file == NULL)
    {
        printf("Cannot create MARKS.TXT\n");
        getch();
        return 1;
    }
    for (i = 1; i <= count; i++)
    {
        printf("Name and marks %d: ", i);
        scanf("%19s %d", name, &marks);
        fprintf(file, "%s %d\n", name, marks);
    }
    fclose(file);

    file = fopen("MARKS.TXT", "r");
    if (file == NULL)
    {
        printf("Cannot open MARKS.TXT\n");
        getch();
        return 1;
    }

    /* fscanf returns how many values it could read */
    printf("\nIn the file:\n");
    while (fscanf(file, "%19s %d", name, &marks) == 2)
    {
        printf("%-20s%4d\n", name, marks);
        sum = sum + marks;
        students++;
    }
    fclose(file);

    if (students > 0)
    {
        printf("Average: %.2f\n", (double)sum / students);
    }

    getch();
    return 0;
}

/*
Output

How many students? 3
Name and marks 1: Asha 91
Name and marks 2: Ravi 64
Name and marks 3: Meera 78

In the file:
Asha                  91
Ravi                  64
Meera                 78
Average: 77.67
*/
