/*******************************************************
 Statement - Customer billing system
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>

#define DATA_FILE "CUSTOMER.DAT"

/* Every customer is one record in the file. Customer 1 is the
   first record, customer 2 the second one, and so on. */
struct customer
{
    long number;
    char name[40];
    char phone[16];
    double balance;
};

void addCustomer(void);
void changeBalance(int isPayment);
void showCustomer(void);
void listCustomers(void);
void printCustomer(struct customer *c);
long countCustomers(void);
int loadCustomer(long number, struct customer *c);
int saveCustomer(struct customer *c);
void readText(char *question, char *text, int size);
double readNumber(char *question);

int main(void)
{
    int choice;

    do
    {
        clrscr();
        printf("CUSTOMER BILLING SYSTEM\n");
        printf("-----------------------\n");
        printf("1. Add a customer\n");
        printf("2. Add a bill\n");
        printf("3. Add a payment\n");
        printf("4. Show a customer\n");
        printf("5. List all customers\n");
        printf("6. Exit\n\n");
        choice = (int)readNumber("Your choice: ");
        printf("\n");

        switch (choice)
        {
            case 1:
                addCustomer();
                break;
            case 2:
                changeBalance(0);
                break;
            case 3:
                changeBalance(1);
                break;
            case 4:
                showCustomer();
                break;
            case 5:
                listCustomers();
                break;
        }

        if (choice != 6)
        {
            printf("\nPress a key to go back to the menu.");
            getch();
        }
    } while (choice != 6);

    return 0;
}

void addCustomer(void)
{
    struct customer c;

    c.number = countCustomers() + 1;
    readText("Name : ", c.name, sizeof(c.name));
    readText("Phone: ", c.phone, sizeof(c.phone));
    c.balance = 0;

    if (saveCustomer(&c))
        printf("Saved as customer number %ld.\n", c.number);
    else
        printf("The customer could not be saved.\n");
}

/* A bill raises the balance, a payment lowers it */
void changeBalance(int isPayment)
{
    struct customer c;
    double amount;

    if (!loadCustomer((long)readNumber("Customer number: "), &c))
    {
        printf("There is no such customer.\n");
        return;
    }

    amount = readNumber(isPayment ? "Payment: " : "Bill: ");
    if (amount <= 0)
    {
        printf("Please enter an amount above 0.\n");
        return;
    }

    c.balance = c.balance + (isPayment ? -amount : amount);
    if (saveCustomer(&c))
        printCustomer(&c);
    else
        printf("The change could not be saved.\n");
}

void showCustomer(void)
{
    struct customer c;

    if (loadCustomer((long)readNumber("Customer number: "), &c))
        printCustomer(&c);
    else
        printf("There is no such customer.\n");
}

void listCustomers(void)
{
    struct customer c;
    long number, count = countCustomers();

    printf("%5s  %-20s%12s\n", "No.", "Name", "Balance");
    for (number = 1; number <= count; number++)
    {
        if (loadCustomer(number, &c))
            printf("%5ld  %-20.20s%12.2f\n",
                   c.number, c.name, c.balance);
    }
}

void printCustomer(struct customer *c)
{
    printf("\nCustomer %ld: %s\n", c->number, c->name);
    printf("Phone  : %s\n", c->phone);
    printf("Balance: %.2f ", c->balance);

    if (c->balance > 0)
        printf("(to pay)\n");
    else if (c->balance < 0)
        printf("(paid too much)\n");
    else
        printf("(all paid)\n");
}

/* The size of the file tells how many records it has */
long countCustomers(void)
{
    FILE *file = fopen(DATA_FILE, "rb");
    long bytes;

    if (file == NULL)
        return 0;
    fseek(file, 0, SEEK_END);
    bytes = ftell(file);
    fclose(file);

    return bytes / (long)sizeof(struct customer);
}

/* Jumps to the record and reads it. Returns 1 if it worked. */
int loadCustomer(long number, struct customer *c)
{
    FILE *file;
    int found;

    if (number < 1 || number > countCustomers())
        return 0;
    file = fopen(DATA_FILE, "rb");
    if (file == NULL)
        return 0;
    fseek(file, (number - 1) * (long)sizeof(*c), SEEK_SET);
    found = fread(c, sizeof(*c), 1, file) == 1;
    fclose(file);

    return found;
}

/* "r+b" changes a file, "w+b" creates a new one */
int saveCustomer(struct customer *c)
{
    FILE *file = fopen(DATA_FILE, "r+b");
    int saved;

    if (file == NULL)
        file = fopen(DATA_FILE, "w+b");
    if (file == NULL)
        return 0;
    fseek(file, (c->number - 1) * (long)sizeof(*c), SEEK_SET);
    saved = fwrite(c, sizeof(*c), 1, file) == 1;
    fclose(file);

    return saved;
}

void readText(char *question, char *text, int size)
{
    printf("%s", question);
    if (fgets(text, size, stdin) == NULL)
        text[0] = '\0';
    text[strcspn(text, "\n")] = '\0';
}

/* Reads a whole line, so that no Enter key is left over */
double readNumber(char *question)
{
    char text[30];

    readText(question, text, sizeof(text));
    return atof(text);
}

/*
Output

Screen 1
CUSTOMER BILLING SYSTEM
-----------------------
1. Add a customer
2. Add a bill
3. Add a payment
4. Show a customer
5. List all customers
6. Exit

Your choice: 1

Name : Asha Verma
Phone: 98765 43210
Saved as customer number 1.

Press a key to go back to the menu.

Screen 2
CUSTOMER BILLING SYSTEM
-----------------------
1. Add a customer
2. Add a bill
3. Add a payment
4. Show a customer
5. List all customers
6. Exit

Your choice: 2

Customer number: 1
Bill: 1500.50

Customer 1: Asha Verma
Phone  : 98765 43210
Balance: 1500.50 (to pay)

Press a key to go back to the menu.

Screen 3
CUSTOMER BILLING SYSTEM
-----------------------
1. Add a customer
2. Add a bill
3. Add a payment
4. Show a customer
5. List all customers
6. Exit

Your choice: 5

  No.  Name                     Balance
    1  Asha Verma               1500.50

Press a key to go back to the menu.
*/
