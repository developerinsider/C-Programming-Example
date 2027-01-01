/*******************************************************
 Statement - Add, subtract and multiply complex numbers
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <conio.h>

struct complex
{
    double real;
    double imag;
};

struct complex add(struct complex a, struct complex b);
struct complex subtract(struct complex a, struct complex b);
struct complex multiply(struct complex a, struct complex b);
void print(const char *text, struct complex number);

int main(void)
{
    struct complex a, b;
    clrscr();

    printf("First number, real and imaginary part : ");
    scanf("%lf %lf", &a.real, &a.imag);
    printf("Second number, real and imaginary part: ");
    scanf("%lf %lf", &b.real, &b.imag);

    print("a    ", a);
    print("b    ", b);
    print("a + b", add(a, b));
    print("a - b", subtract(a, b));
    print("a * b", multiply(a, b));

    getch();
    return 0;
}

struct complex add(struct complex a, struct complex b)
{
    struct complex result;

    result.real = a.real + b.real;
    result.imag = a.imag + b.imag;
    return result;
}

struct complex subtract(struct complex a, struct complex b)
{
    struct complex result;

    result.real = a.real - b.real;
    result.imag = a.imag - b.imag;
    return result;
}

/* i * i is -1, so the last product is subtracted */
struct complex multiply(struct complex a, struct complex b)
{
    struct complex result;

    result.real = a.real * b.real - a.imag * b.imag;
    result.imag = a.real * b.imag + a.imag * b.real;
    return result;
}

void print(const char *text, struct complex number)
{
    if (number.imag < 0)
        printf("%s = %.2f - %.2fi\n", text, number.real,
               -number.imag);
    else
        printf("%s = %.2f + %.2fi\n", text, number.real,
               number.imag);
}

/*
Output

First number, real and imaginary part : 3 4
Second number, real and imaginary part: 1 -2
a     = 3.00 + 4.00i
b     = 1.00 - 2.00i
a + b = 4.00 + 2.00i
a - b = 2.00 + 6.00i
a * b = 11.00 - 2.00i
*/
