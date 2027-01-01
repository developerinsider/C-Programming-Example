/*******************************************************
 Statement - Tree traversal: preorder, inorder,
             postorder and level order
 Programmer - Vineet Choudhary
 Written For - https://developerinsider.co
 *******************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <conio.h>

#define MAX 30

struct node
{
    int value;
    struct node *left, *right;
};

/* Smaller values go to the left, all others to the right */
struct node *insert(struct node *root, int value)
{
    if (root == NULL)
    {
        root = (struct node *)malloc(sizeof(struct node));
        if (root == NULL)
            return NULL;
        root->value = value;
        root->left = root->right = NULL;
    }
    else if (value < root->value)
        root->left = insert(root->left, value);
    else
        root->right = insert(root->right, value);
    return root;
}

void preorder(struct node *root)
{
    if (root == NULL)
        return;
    printf(" %d", root->value);
    preorder(root->left);
    preorder(root->right);
}

void inorder(struct node *root)
{
    if (root == NULL)
        return;
    inorder(root->left);
    printf(" %d", root->value);
    inorder(root->right);
}

void postorder(struct node *root)
{
    if (root == NULL)
        return;
    postorder(root->left);
    postorder(root->right);
    printf(" %d", root->value);
}

/* Level by level, with a queue */
void levelorder(struct node *root)
{
    struct node *queue[MAX], *item;
    int front = 0, rear = 0;

    if (root != NULL)
        queue[rear++] = root;
    while (front < rear)
    {
        item = queue[front++];
        printf(" %d", item->value);
        if (item->left != NULL)
            queue[rear++] = item->left;
        if (item->right != NULL)
            queue[rear++] = item->right;
    }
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
    int value, count = 0;
    clrscr();

    printf("Enter up to %d numbers, 0 ends the list:\n", MAX);
    while (count < MAX && scanf("%d", &value) == 1 && value != 0)
    {
        root = insert(root, value);
        count++;
    }

    printf("\nPreorder:   ");
    preorder(root);
    printf("\nInorder:    ");
    inorder(root);
    printf("\nPostorder:  ");
    postorder(root);
    printf("\nLevel order:");
    levelorder(root);
    printf("\n");

    freeTree(root);
    getch();
    return 0;
}

/*
Output

Enter up to 30 numbers, 0 ends the list:
50 30 70 20 40 60 80 0

Preorder:    50 30 20 40 70 60 80
Inorder:     20 30 40 50 60 70 80
Postorder:   20 40 30 60 80 70 50
Level order: 50 30 70 20 40 60 80
*/
