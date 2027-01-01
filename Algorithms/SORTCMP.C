/*******************************************************
 Statement - Compare sorting algorithms:
             count how often they compare two numbers
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

#define MAX 400

int a[MAX], copy[MAX];
long steps;

/* Compares two numbers and counts it */
int less(int x, int y)
{
    steps++;
    return x < y;
}

void bubble(int n)
{
    int i, j, x;
    for (i = n - 1; i > 0; i--)
        for (j = 0; j < i; j++)
            if (less(a[j + 1], a[j]))
            {
                x = a[j];
                a[j] = a[j + 1];
                a[j + 1] = x;
            }
}

void insertion(int n)
{
    int i, j, x;
    for (i = 1; i < n; i++)
    {
        x = a[i];
        for (j = i; j > 0 && less(x, a[j - 1]); j--)
            a[j] = a[j - 1];
        a[j] = x;
    }
}

void quick(int left, int right)
{
    int i, last = left, x;
    if (left >= right)
        return;
    for (i = left; i < right; i++)
        if (less(a[i], a[right]))
        {
            x = a[i];
            a[i] = a[last];
            a[last++] = x;
        }
    x = a[right];
    a[right] = a[last];
    a[last] = x;
    quick(left, last - 1);
    quick(last + 1, right);
}

void merge(int left, int right)
{
    int middle = (left + right) / 2, i, j, k;
    if (left >= right)
        return;
    merge(left, middle);
    merge(middle + 1, right);
    for (k = left; k <= right; k++)
        copy[k] = a[k];
    i = left;
    j = middle + 1;
    for (k = left; k <= right; k++)
    {
        if (i > middle)
            a[k] = copy[j++];
        else if (j > right || !less(copy[j], copy[i]))
            a[k] = copy[i++];
        else
            a[k] = copy[j++];
    }
}

/* Mixes the numbers in the same way every time */
void fill(int n)
{
    int i;
    for (i = 0; i < n; i++)
        a[i] = (int)((i * 7919L) % 1009);
    steps = 0;
}

int main(void)
{
    int n;
    clrscr();

    printf("Numbers   Bubble  Insertion   Quick   Merge\n");
    for (n = 50; n <= MAX; n = n * 2)
    {
        fill(n);
        bubble(n);
        printf("%7d %8ld", n, steps);
        fill(n);
        insertion(n);
        printf(" %10ld", steps);
        fill(n);
        quick(0, n - 1);
        printf(" %7ld", steps);
        fill(n);
        merge(0, n - 1);
        printf(" %7ld\n", steps);
    }

    getch();
    return 0;
}

/*
Output

Numbers   Bubble  Insertion   Quick   Merge
     50     1225        664     270     216
    100     4950       2619     660     535
    200    19900      10324    1540    1260
    400    79800      40450    3409    2922
*/
