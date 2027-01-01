/*******************************************************
 Statement - AVL tree: a search tree that keeps its balance
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <conio.h>

struct node
{
    int value, height;
    struct node *left, *right;
};

int height(struct node *item)
{
    return item == NULL ? 0 : item->height;
}

void measure(struct node *item)
{
    int left = height(item->left), right = height(item->right);
    item->height = (left > right ? left : right) + 1;
}

/* The left child moves up, and the old root goes down */
struct node *rotateRight(struct node *root)
{
    struct node *up = root->left;

    printf("  rotate right at %d\n", root->value);
    root->left = up->right;
    up->right = root;
    measure(root);
    measure(up);
    return up;
}

struct node *rotateLeft(struct node *root)
{
    struct node *up = root->right;

    printf("  rotate left at %d\n", root->value);
    root->right = up->left;
    up->left = root;
    measure(root);
    measure(up);
    return up;
}

struct node *insert(struct node *root, int value)
{
    int balance;

    if (root == NULL)
    {
        root = (struct node *)malloc(sizeof(struct node));
        if (root == NULL)
            return NULL;
        root->value = value;
        root->height = 1;
        root->left = root->right = NULL;
        return root;
    }
    if (value == root->value)
        return root;    /* each value only once */
    if (value < root->value)
        root->left = insert(root->left, value);
    else
        root->right = insert(root->right, value);

    measure(root);
    balance = height(root->left) - height(root->right);
    if (balance > 1)     /* the left side is too high */
    {
        if (height(root->left->left) < height(root->left->right))
            root->left = rotateLeft(root->left);
        return rotateRight(root);
    }
    if (balance < -1)    /* the right side is too high */
    {
        if (height(root->right->right) < height(root->right->left))
            root->right = rotateRight(root->right);
        return rotateLeft(root);
    }
    return root;
}

/* Prints the tree on its side: the root is on the left */
void show(struct node *root, int level)
{
    if (root == NULL)
        return;
    show(root->right, level + 1);
    printf("%*d\n", 6 * level + 4, root->value);
    show(root->left, level + 1);
}

void freeTree(struct node *root)
{
    if (root == NULL)
        return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main(void)
{
    struct node *root = NULL;
    int value;
    clrscr();

    printf("Enter numbers, 0 ends the list:\n");
    while (scanf("%d", &value) == 1 && value != 0)
        root = insert(root, value);

    printf("\n");
    show(root, 0);
    printf("\nHeight: %d\n", height(root));

    freeTree(root);
    getch();
    return 0;
}

/*
Output

Enter numbers, 0 ends the list:
10 20 30 40 50 25 0
  rotate left at 10
  rotate left at 30
  rotate right at 40
  rotate left at 20

              50
        40
  30
              25
        20
              10

Height: 3
*/
