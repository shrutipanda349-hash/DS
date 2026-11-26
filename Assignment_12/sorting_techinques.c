
/*
Sorting Techniques:
1. Array Insertion
2. Bubble Sort
3. Selection Sort
4. Insertion Sort
5. Exit
*/

#include <stdio.h>
#include <stdlib.h>

int i, j, n, a[100];

// Function declarations
void insert();
void bubble_sort();
void selection_sort();
void insertion_sort();

// Main function
int main()
{
    int choice;
    char ch;

    do
    {
        printf("\n___________Sorting Techniques____________\n");
        printf("\n");
        printf("1. INSERT ARRAY ELEMENTS\n");
        printf("2. BUBBLE SORT\n");
        printf("3. SELECTION SORT\n");
        printf("4. INSERTION SORT\n");
        printf("5. EXIT\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                insert();
                break;

            case 2:
                bubble_sort();
                break;

            case 3:
                selection_sort();
                break;

            case 4:
                insertion_sort();
                break;

            case 5:
                printf("Program ended.\n");
                return 0;

            default:
                printf("Invalid choice!\n");
        }

        printf("\nDo you want to continue? (Y/N): ");
        scanf(" %c", &ch);

    } while(ch == 'Y' || ch == 'y');

    printf("Program ended.\n");

    return 0;
}

// Array element insertion
void insert()
{
    printf("Enter size of array: ");
    scanf("%d", &n);

    if(n <= 0 || n > 100)
    {
        printf("Invalid array size!\n");
        n = 0;
        return;
    }

    printf("Enter array elements:\n");

    for(i = 0; i < n; i++)
    {
        scanf("%d", &a[i]);
    }

    printf("Array elements are:\n");

    for(i = 0; i < n; i++)
    {
        printf("%d\t", a[i]);
    }

    printf("\nElements inserted successfully.\n");
}

// Bubble Sort
void bubble_sort()
{
    int temp;

    if(n == 0)
    {
        printf("First insert array elements!\n");
        return;
    }

    for(i = 0; i < n - 1; i++)
    {
        for(j = 0; j < n - 1 - i; j++)
        {
            if(a[j] > a[j + 1])
            {
                temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
            }
        }
    }

    printf("Bubble Sorted Array:\n");

    for(i = 0; i < n; i++)
    {
        printf("%d\t", a[i]);
    }

    printf("\n");
}

// Selection Sort
void selection_sort()
{
    int temp, min;

    if(n == 0)
    {
        printf("First insert array elements!\n");
        return;
    }

    for(i = 0; i < n - 1; i++)
    {
        min = i;

        for(j = i + 1; j < n; j++)
        {
            if(a[j] < a[min])
            {
                min = j;
            }
        }

        temp = a[i];
        a[i] = a[min];
        a[min] = temp;
    }

    printf("Selection Sorted Array:\n");

    for(i = 0; i < n; i++)
    {
        printf("%d\t", a[i]);
    }

    printf("\n");
}

// Insertion Sort
void insertion_sort()
{
    int temp;

    if(n == 0)
    {
        printf("First insert array elements!\n");
        return;
    }

    for(i = 1; i < n; i++)
    {
        temp = a[i];
        j = i - 1;

        while(j >= 0 && a[j] > temp)
        {
            a[j + 1] = a[j];
            j--;
        }

        a[j + 1] = temp;
    }

    printf("Insertion Sorted Array:\n");

    for(i = 0; i < n; i++)
    {
        printf("%d\t", a[i]);
    }

    printf("\n");
}

