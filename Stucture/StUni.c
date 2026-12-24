/*******************************************************
 Statement - Use structures inside a union
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

struct student
{
    char name[30];
    int roll;
    float percentage;
};

struct teacher
{
    char name[30];
    char subject[20];
};

/* A person is a student or a teacher, never both.
   So both structures can share the same memory. */
union person
{
    struct student student;
    struct teacher teacher;
};

int main(void)
{
    union person p;
    char kind;
    clrscr();

    printf("Student or teacher (s/t)? ");
    scanf(" %c", &kind);

    if (kind == 's')
    {
        printf("Enter name, roll number and percentage: ");
        scanf("%29s %d %f", p.student.name, &p.student.roll,
              &p.student.percentage);
        printf("%s has roll number %d and %.1f percent.\n",
               p.student.name, p.student.roll,
               p.student.percentage);
    }
    else
    {
        printf("Enter name and subject: ");
        scanf("%29s %19s", p.teacher.name, p.teacher.subject);
        printf("%s teaches %s.\n",
               p.teacher.name, p.teacher.subject);
    }

    printf("\nstudent: %d bytes\n", (int)sizeof(struct student));
    printf("teacher: %d bytes\n", (int)sizeof(struct teacher));
    printf("union  : %d bytes\n", (int)sizeof(union person));

    getch();
    return 0;
}

/*
Output

Run 1
Student or teacher (s/t)? s
Enter name, roll number and percentage: Asha 7 82.5
Asha has roll number 7 and 82.5 percent.

student: 36 bytes
teacher: 50 bytes
union  : 50 bytes

Run 2
Student or teacher (s/t)? t
Enter name and subject: Meera Physics
Meera teaches Physics.

student: 36 bytes
teacher: 50 bytes
union  : 50 bytes
*/
