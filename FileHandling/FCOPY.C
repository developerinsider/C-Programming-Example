/*******************************************************
 Statement - Copy a file
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

int main(void)
{
    FILE *source, *target;
    char from[80], to[80];
    long bytes = 0;
    int c;
    clrscr();

    printf("Copy from: ");
    scanf("%79s", from);
    printf("Copy to  : ");
    scanf("%79s", to);

    source = fopen(from, "rb");
    if (source == NULL)
    {
        printf("Cannot open %s\n", from);
        getch();
        return 1;
    }

    /* "wb" empties a file that exists already. Check first,
       so that no file is lost by mistake. */
    target = fopen(to, "rb");
    if (target != NULL)
    {
        printf("%s exists already.\n", to);
        fclose(target);
        fclose(source);
        getch();
        return 1;
    }

    target = fopen(to, "wb");
    if (target == NULL)
    {
        printf("Cannot create %s\n", to);
        fclose(source);
        getch();
        return 1;
    }

    while ((c = fgetc(source)) != EOF)
    {
        fputc(c, target);
        bytes++;
    }

    fclose(source);
    fclose(target);
    printf("%ld bytes copied.\n", bytes);

    getch();
    return 0;
}

/*
Output

Copy from: EMP.TXT
Copy to  : COPY.TXT
47 bytes copied.
*/
