/ Menu driven for Operations on BST - Non Recursive (Iterative)
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

// Declaration - from your notes
struct node
{
    int info;
    struct node *left_child;
    struct node *right_child;
};

// Prototype declaration
struct node *createNode(int);
struct node *insert(struct node *, int);
struct node *search(struct node *, int);
struct node *deleteNode(struct node *, int);
struct node *findMin(struct node *);
void inorder(struct node *);

// Main function
int main()
{
    struct node *root = NULL;
    struct node *temp;
    int choice, item;
    char ch;

    do
    {
        printf("\n----Operations on BST (Non-Recursive)----\n");
        printf("1. Create / Insert a node\n");
        printf("2. Search a node\n");
        printf("3. Delete a node\n");
        printf("4. Display (Inorder Traversal)\n");
        printf("5. Exit\n");
        printf("Enter your choice:\n");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                printf("Enter value to insert in BST: ");
                scanf("%d", &item);
                root = insert(root, item);
                printf("Node %d inserted successfully\n", item);
                break;

            case 2:
                printf("Enter value to search: ");
                scanf("%d", &item);
                temp = search(root, item);
                if(temp == NULL)
                    printf("Node %d NOT found\n", item);
                else
                    printf("Node %d FOUND\n", item);
                break;

            case 3:
                printf("Enter value to delete: ");
                scanf("%d", &item);
                root = deleteNode(root, item);
                printf("Node %d deleted (if present)\n", item);
                break;

            case 4:
                printf("Inorder Traversal (Sorted order): ");
                if(root == NULL)
                    printf("Tree is empty");
                else
                    inorder(root);
                printf("\n");
                break;

            case 5:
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

// To create a new node - same as your notes
struct node *createNode(int item)
{
    struct node *newnode;
    newnode = (struct node *)malloc(sizeof(struct node));
    newnode->info = item;
    newnode->left_child = NULL;
    newnode->right_child = NULL;
    return newnode;
}

// NON-RECURSIVE INSERT - using while loop + parent pointer
struct node *insert(struct node *root, int item)
{
    struct node *newnode, *curr, *parent;
    newnode = createNode(item);

    if(root == NULL)
        return newnode;

    curr = root;
    parent = NULL;

    while(curr != NULL)
    {
        parent = curr;
        if(item < curr->info)
            curr = curr->left_child;
        else if(item > curr->info)
            curr = curr->right_child;
        else
        {
            printf("Duplicate value not allowed\n");
            free(newnode);
            return root;
        }
    }

    if(item < parent->info)
        parent->left_child = newnode;
    else
        parent->right_child = newnode;

    return root;
}

// NON-RECURSIVE SEARCH - using while loop
struct node *search(struct node *root, int item)
{
    struct node *curr = root;

    while(curr != NULL && curr->info != item)
    {
        if(item < curr->info)
            curr = curr->left_child;
        else
            curr = curr->right_child;
    }
    return curr; // NULL if not found, node if found
}

// To find minimum - iterative
struct node *findMin(struct node *root)
{
    while(root->left_child != NULL)
        root = root->left_child;
    return root;
}

// NON-RECURSIVE DELETE
struct node *deleteNode(struct node *root, int item)
{
    struct node *curr = root, *parent = NULL;
    struct node *succ, *succParent, *child;

    // Step 1: Find node to delete + its parent
    while(curr != NULL && curr->info != item)
    {
        parent = curr;
        if(item < curr->info)
            curr = curr->left_child;
        else
            curr = curr->right_child;
    }

    if(curr == NULL)
    {
        printf("Node %d not found\n", item);
        return root;
    }

    // Step 2: Node has 2 children -> find inorder successor
    if(curr->left_child != NULL && curr->right_child != NULL)
    {
        succParent = curr;
        succ = curr->right_child;
        while(succ->left_child != NULL)
        {
            succParent = succ;
            succ = succ->left_child;
        }
        curr->info = succ->info; // copy successor value
        // Now delete successor node
        parent = succParent;
        curr = succ;
    }

    // Step 3: Node has 0 or 1 child
    if(curr->left_child != NULL)
        child = curr->left_child;
    else
        child = curr->right_child;

    if(parent == NULL) // deleting root
    {
        free(curr);
        return child;
    }

    if(parent->left_child == curr)
        parent->left_child = child;
    else
        parent->right_child = child;

    free(curr);
    return root;
}

// NON-RECURSIVE INORDER - using STACK
void inorder(struct node *root)
{
    struct node *stack[MAX];
    int top = -1;
    struct node *curr = root;

    while(curr != NULL || top != -1)
    {
        // Go to leftmost
        while(curr != NULL)
        {
            stack[++top] = curr;
            curr = curr->left_child;
        }
        // Visit node
        curr = stack[top--];
        printf("%d\t", curr->info);
        // Go to right
        curr = curr->right_child;
    }
}

