/*******************************************************
 Statement - Binary search tree: insert numbers, print
             them in order and search a number
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <conio.h>

struct node
{
    int value;
    struct node *left;      /* smaller numbers */
    struct node *right;     /* larger numbers */
};

struct node *insert(struct node *root, int value);
void printInOrder(struct node *root);
int search(struct node *root, int value);
void freeTree(struct node *root);

int main(void)
{
    struct node *root = NULL;
    int value, found;
    clrscr();

    printf("Enter numbers, 0 ends the list: ");
    while (scanf("%d", &value) == 1 && value != 0)
    {
        root = insert(root, value);
    }
    if (root == NULL)
    {
        printf("The tree is empty.\n");
        getch();
        return 0;
    }

    printf("In order: ");
    printInOrder(root);
    printf("\n");

    printf("Which number do you look for? ");
    scanf("%d", &value);

    printf("Path: ");
    found = search(root, value);
    printf("\n");
    if (found)
    {
        printf("%d is in the tree.\n", value);
    }
    else
    {
        printf("%d is not in the tree.\n", value);
    }

    freeTree(root);
    getch();
    return 0;
}

/* Walks down to the free place for the number and returns
   the root. A number that is there already is not added. */
struct node *insert(struct node *root, int value)
{
    if (root == NULL)
    {
        root = (struct node *)malloc(sizeof(struct node));
        if (root == NULL)
        {
            printf("Not enough memory.\n");
            return NULL;
        }
        root->value = value;
        root->left = NULL;
        root->right = NULL;
    }
    else if (value < root->value)
    {
        root->left = insert(root->left, value);
    }
    else if (value > root->value)
    {
        root->right = insert(root->right, value);
    }

    return root;
}

/* First the smaller numbers, then this one, then the larger */
void printInOrder(struct node *root)
{
    if (root != NULL)
    {
        printInOrder(root->left);
        printf("%d ", root->value);
        printInOrder(root->right);
    }
}

/* Prints the path and returns 1 if the number is there */
int search(struct node *root, int value)
{
    while (root != NULL)
    {
        printf("%d ", root->value);
        if (value == root->value)
        {
            return 1;
        }

        if (value < root->value)
        {
            root = root->left;
        }
        else
        {
            root = root->right;
        }
    }

    return 0;
}

/* Frees the two sides first, because the node knows them */
void freeTree(struct node *root)
{
    if (root != NULL)
    {
        freeTree(root->left);
        freeTree(root->right);
        free(root);
    }
}

/*
Output

Run 1
Enter numbers, 0 ends the list: 42 17 65 8 23 50 0
In order: 8 17 23 42 50 65
Which number do you look for? 23
Path: 42 17 23
23 is in the tree.

Run 2
Enter numbers, 0 ends the list: 42 17 65 8 23 50 0
In order: 8 17 23 42 50 65
Which number do you look for? 60
Path: 42 65 50
60 is not in the tree.
*/
