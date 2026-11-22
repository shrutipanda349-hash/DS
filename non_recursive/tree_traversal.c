/ Menu driven for Tree Traversal - Non Recursive (Iterative)
#include <stdio.h>
#include <stdlib.h>
#define MAX 100

// Declaration - from your notes
struct node
{
    int info;
    struct node *left;
    struct node *right;
};

// Prototype declaration
struct node *createNode(int);
void preorder(struct node *);
void inorder(struct node *);
void postorder(struct node *);

// Main function
int main()
{
    struct node *root = NULL;
    int choice;
    char ch;

    // Same tree as your notes
    root = createNode(1);
    root->left = createNode(2);
    root->right = createNode(3);
    root->left->left = createNode(4);
    root->left->right = createNode(5);

    do
    {
        printf("\n----Tree Traversal (Non-Recursive)----\n");
        printf("1. Preorder Traversal\n");
        printf("2. Inorder Traversal\n");
        printf("3. Postorder Traversal\n");
        printf("4. Exit\n");
        printf("Enter your choice:\n");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                printf("Preorder Traversal: ");
                preorder(root);
                printf("\n");
                break;
            case 2:
                printf("Inorder Traversal: ");
                inorder(root);
                printf("\n");
                break;
            case 3:
                printf("Postorder Traversal: ");
                postorder(root);
                printf("\n");
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
        printf("Do you want to continue(y/n): ");
        scanf(" %c", &ch);
    }
    while(ch == 'Y' || ch == 'y');

    printf("Program ended\n");
    return 0;
}

// Create node - same as your notes
struct node *createNode(int item)
{
    struct node *newnode = (struct node *)malloc(sizeof(struct node));
    newnode->info = item;
    newnode->left = NULL;
    newnode->right = NULL;
    return newnode;
}

// NON-RECURSIVE PREORDER - Root -> Left -> Right
// Logic: Push root, Pop -> Print -> Push Right then Left
void preorder(struct node *root)
{
    struct node *stack[MAX];
    int top = -1;
    struct node *curr;

    if(root == NULL)
        return;

    stack[++top] = root;

    while(top != -1)
    {
        curr = stack[top--];
        printf("%d\t", curr->info);

        if(curr->right != NULL)
            stack[++top] = curr->right;
        if(curr->left != NULL)
            stack[++top] = curr->left;
    }
}

// NON-RECURSIVE INORDER - Left -> Root -> Right
// Logic: Go to leftmost, Pop -> Print -> Go to right
void inorder(struct node *root)
{
    struct node *stack[MAX];
    int top = -1;
    struct node *curr = root;

    while(curr != NULL || top != -1)
    {
        while(curr != NULL)
        {
            stack[++top] = curr;
            curr = curr->left;
        }
        curr = stack[top--];
        printf("%d\t", curr->info);
        curr = curr->right;
    }
}

// NON-RECURSIVE POSTORDER - Left -> Right -> Root
// Logic: Using 2 Stacks - Push to stack1, Pop to stack2, then Print stack2
void postorder(struct node *root)
{
    struct node *stack1[MAX], *stack2[MAX];
    int top1 = -1, top2 = -1;
    struct node *curr;

    if(root == NULL)
        return;

    stack1[++top1] = root;

    while(top1 != -1)
    {
        curr = stack1[top1--];
        stack2[++top2] = curr;

        if(curr->left != NULL)
            stack1[++top1] = curr->left;
        if(curr->right != NULL)
            stack1[++top1] = curr->right;
    }

    while(top2 != -1)
    {
        curr = stack2[top2--];
        printf("%d\t", curr->info);
    }
}
