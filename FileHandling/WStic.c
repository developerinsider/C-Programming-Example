/*******************************************************
 Statement - Write a structure to a file and read it back
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

struct student
{
    int roll;
    char name[12];
    int percent;
};

int main(void)
{
    struct student written = {96, "Vineet", 76};
    struct student loaded;
    FILE *file;
    clrscr();

    /* "wb" is write binary: the bytes are stored unchanged */
    file = fopen("STUDENT.DAT", "wb");
    if (file == NULL)
    {
        printf("Cannot create STUDENT.DAT\n");
        getch();
        return 1;
    }
    fwrite(&written, sizeof(written), 1, file);
    fclose(file);

    /* "rb" is read binary */
    file = fopen("STUDENT.DAT", "rb");
    if (file == NULL)
    {
        printf("Cannot open STUDENT.DAT\n");
        getch();
        return 1;
    }

    /* fread returns how many structures it could read */
    if (fread(&loaded, sizeof(loaded), 1, file) == 1)
    {
        printf("Roll   : %d\n", loaded.roll);
        printf("Name   : %s\n", loaded.name);
        printf("Percent: %d\n", loaded.percent);
    }
    fclose(file);

    getch();
    return 0;
}

/*
Output

Roll   : 96
Name   : Vineet
Percent: 76
*/
