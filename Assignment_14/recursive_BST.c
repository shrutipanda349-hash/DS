//Menu driven for recursive Binary Search Tree
#include<stdio.h>
#include<stdlib.h>
//Decalaration  
struct node
{
	int info;
	struct node*left_child;
	struct node*right_child;
};
//prototype decalaration
struct node* createNode(int );
struct node*insert(struct node*,int);
struct node*search(struct node*,int);
struct node*deleteNode(struct node*,int);
struct node*findMin(struct node*);
void inorder(struct node*);
//main function
int main()
{
	struct node*root=NULL;
	struct node*temp;
	int n, choice,item;
	char ch;

	do{
		printf("\n----Operation of Binary Search Tree----\n");
		printf("1.Creating/Inserting a node\n");
		printf("2.Searching a node\n");
		printf("3.Deleting a node\n");
		printf("4.Display(Inorder)\n");
		printf("5.Exit\n");
		printf("Enter your choice:\n");
		scanf("%d",&choice);
		switch(choice)
		{
			case 1: 
				printf("Enter number of nodes to be inserted in BST:");
				scanf("%d",&n);
				printf("Enter value of node to be inserted in the BST:");
				for(int i=0;i<n;i++)
				{scanf("%d",&item);
				root=insert(root,item);
				}
				printf("Elements inserted successfully");
				printf("\n");
				break;
			case 2:
				printf("Enter value to search:");
				scanf("%d",&item);
				temp=search(root,item);
				if(temp==NULL)
				printf("%d not found in the tree",item);
				else
				 printf("%d found successfully",item);
				printf("\n");
				break;

			case 3:
                		printf("Enter value to delete: ");
                		scanf("%d", &item);
                		root = deleteNode(root, item);
                		printf("Node %d deleted.\n", item);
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
				printf("Ivalid choice\n");
		}
	printf("Do you want to continue(y/n):");
	scanf(" %c",&ch);
	}
while(ch=='Y'||ch=='y');
printf("Program ended\n");
return 0;
}
//to create a new node
struct node*createNode(int item)
{
	struct node*newnode;
	newnode=(struct node*)malloc(sizeof(struct node));
	newnode->info=item;
	newnode->left_child=NULL;
	newnode->right_child=NULL;
	return newnode;
}
//To insert a node
struct node*insert(struct node*root,int item)
{

	if(root==NULL)
	{
		return createNode(item);
	}
	if(item<root->info)
		 root->left_child=insert(root->left_child,item);
	else if(item>root->info) 
	{ root->right_child=insert(root->right_child,item);
		return root;
	}
}
//inorder traversal
void inorder(struct node*root)
{
	if(root!=NULL)
{
	inorder(root->left_child);
	printf("%d\t",root->info);
	inorder(root->right_child);
}
}
//searching a node
struct node*search(struct node*root,int item)
{
	if((root==NULL)||root->info==item)
		return root;
	if(root->info<item)
		return search(root->right_child,item);
	else
		return search(root->left_child,item);
}
//find min value-inorder successor
struct node*findMin(struct node* root)
{
	while(root->left_child!=NULL)
	{
		root=root->left_child;
		return root;
	}
}

//To delete a node
struct node*deleteNode(struct node*root,int item)
{
	struct node*temp;
	if(root==NULL)
	return root;
	if(item<root->info)
		root->left_child=deleteNode(root->left_child,item);
	else if(item>root->info)
		root->right_child=deleteNode(root->right_child,item);
	else
	{
		//leaf node
		if(root->left_child==NULL)
		{
			temp=root->right_child;
			free(root);
			return temp;
		}else if(root->right_child==NULL)
		{
			temp=root->left_child;
			free(root);
			return temp;
		}
		//replace in inorder successor
		temp=findMin(root->right_child);
		root->info=temp->info;
		root->right_child=deleteNode(root->right_child,
		temp->info);
	}
	return root;
}


