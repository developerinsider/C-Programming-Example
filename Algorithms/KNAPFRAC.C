/*******************************************************
 Statement - Fractional knapsack: a greedy method
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 10

struct item
{
    int number, weight, value;
};

int main(void)
{
    struct item list[MAX], x;
    int items, room, i, j, take;
    float total = 0;
    clrscr();

    printf("How many items (1 to %d)? ", MAX);
    scanf("%d", &items);
    printf("The bag carries: ");
    scanf("%d", &room);
    if (items < 1 || items > MAX || room < 1)
    {
        printf("This does not work.\n");
        getch();
        return 0;
    }

    /* The best value for its weight comes first */
    printf("Weight and value:\n");
    for (i = 0; i < items; i++)
    {
        printf("Item %d: ", i + 1);
        scanf("%d %d", &x.weight, &x.value);
        x.number = i + 1;
        for (j = i; j > 0 && (float)x.value / x.weight >
             (float)list[j - 1].value / list[j - 1].weight; j--)
            list[j] = list[j - 1];
        list[j] = x;
    }

    printf("\nItem  Value per kg  We take\n");
    for (i = 0; i < items && room > 0; i++)
    {
        x = list[i];
        take = x.weight < room ? x.weight : room;
        printf("%4d %13.2f  %d of %d kg\n", x.number,
               (float)x.value / x.weight, take, x.weight);
        total = total + (float)x.value * take / x.weight;
        room = room - take;
    }
    printf("\nValue in the bag: %.2f\n", total);

    getch();
    return 0;
}

/*
Output

How many items (1 to 10)? 3
The bag carries: 50
Weight and value:
Item 1: 10 60
Item 2: 20 100
Item 3: 30 120

Item  Value per kg  We take
   1          6.00  10 of 10 kg
   2          5.00  20 of 20 kg
   3          4.00  20 of 30 kg

Value in the bag: 240.00
*/
