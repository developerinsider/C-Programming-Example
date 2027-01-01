/*******************************************************
 Statement - Paging: turn a logical address
             into a physical address
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 16

int main(void)
{
    long frame[MAX], size, address, page, offset;
    int pages, i;
    clrscr();

    printf("Size of a page in bytes: ");
    scanf("%ld", &size);
    printf("Pages of the process (1 to %d): ", MAX);
    scanf("%d", &pages);
    if (size < 1 || pages < 1 || pages > MAX)
    {
        printf("This does not work.\n");
        getch();
        return 0;
    }
    printf("Frame of each page: ");
    for (i = 0; i < pages; i++)
        scanf("%ld", &frame[i]);

    printf("\nLogical address (-1 to stop): ");
    scanf("%ld", &address);
    while (address >= 0)
    {
        page = address / size;
        offset = address % size;
        printf("Page %ld, offset %ld: ", page, offset);
        if (page >= pages)
            printf("the process has no such page\n");
        else
            printf("frame %ld, physical address %ld\n",
                   frame[(int)page],
                   frame[(int)page] * size + offset);

        printf("\nLogical address (-1 to stop): ");
        scanf("%ld", &address);
    }

    getch();
    return 0;
}

/*
Output

Size of a page in bytes: 1024
Pages of the process (1 to 16): 4
Frame of each page: 5 2 7 0

Logical address (-1 to stop): 2060
Page 2, offset 12: frame 7, physical address 7180

Logical address (-1 to stop): 1023
Page 0, offset 1023: frame 5, physical address 6143

Logical address (-1 to stop): 5000
Page 4, offset 904: the process has no such page

Logical address (-1 to stop): -1
*/
