// merge sort

#include <stdio.h>

void DIVIDE(int arr[], int beg, int end);
void CONQUER(int arr[], int beg, int mid, int end);

int main()
{
    int arr[100], n, i;

    printf("Enter the number of elements: ");
    scanf("%d", &n);

    printf("Enter array elements:\n");
    for(i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
    }

    DIVIDE(arr, 0, n - 1);

    printf("\nSorted array is:\n");
    for(i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }

    return 0;
}

void DIVIDE(int arr[], int beg, int end)
{
    int mid;

    if(beg < end)
    {
        mid = (beg + end) / 2;

        DIVIDE(arr, beg, mid);
        DIVIDE(arr, mid + 1, end);

        CONQUER(arr, beg, mid, end);
    }
}

void CONQUER(int arr[], int beg, int mid, int end)
{
    int LeftArray[100], RightArray[100];
    int n1, n2;
    int i, j, k;

    n1 = mid - beg + 1;
    n2 = end - mid;

    for(i = 0; i < n1; i++)
    {
        LeftArray[i] = arr[beg + i];
    }

    for(j = 0; j < n2; j++)
    {
        RightArray[j] = arr[mid + 1 + j];
    }

    i = 0;
    j = 0;
    k = beg;

    while(i < n1 && j < n2)
    {
        if(LeftArray[i] <= RightArray[j])
        {
            arr[k] = LeftArray[i];
            i++;
        }
        else
        {
            arr[k] = RightArray[j];
            j++;
        }
        k++;
    }

    while(i < n1)
    {
        arr[k] = LeftArray[i];
        i++;
        k++;
    }

    while(j < n2)
    {
        arr[k] = RightArray[j];
        j++;
        k++;
    }
}

