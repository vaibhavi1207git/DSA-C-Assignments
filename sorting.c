#include <stdio.h>
#define MAX 100
int arr[MAX], n;

void readArray()
{
    int i;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    if (n < 1 || n > MAX)
    {
        printf("Invalid size!\n");
        n = 0; // resetting n zero to avoid further errors
        return;
    }

    printf("Enter array elements:\n");

    for (i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
    }
}

void display()
{
    int i;

    
    for (i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void selectionSort() // select  the minimum and swap
{
    int i, j, min, temp;

    for (i = 0; i < n - 1; i++)
    {
        min = i;                 //consider i minimum

        for (j = i + 1; j < n; j++) // start from i+1 coz  i already considered mininmum
        {
            if (arr[j] < arr[min])         //compare with every element
            {
                min = j;                   //found minm
            }
        }

        temp = arr[i];                //swap
        arr[i] = arr[min];
        arr[min] = temp;
    }
}

void bubblesort() // compare two adjecent and swap and push max to last
{
    int i, j, temp, swapped;

    for (i = 0; i < n-1; i++)
    {
        swapped = 0; // setting 0 before staring loop
        for (j = 0; j < n - 1 - i; j++)     //-i coz after every pass last element is already sorted
        {    if (arr[j] > arr[j + 1]) //check adjecent 
            {
                swapped = 1;      
                temp = arr[j];        //swap
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }

        if(swapped==0)  //full pass and no swap then array is sorted 
        break;
    }
}

void insertionSort()   // pick an element, place it at its right position
{
    int i, j, key;

    for (i = 1; i < n; i++)
    {
        key = arr[i];          // element to insert
        j = i - 1;

        while (j >= 0 && arr[j] > key)
        {
            arr[j + 1] = arr[j];   // shift bigger elements right
            j--;
        }
        arr[j + 1] = key;          // place key in its position
    }
}
void quickSort(int low, int high)       //
{
    int i, j, pivot, temp;

    if (low < high)             //means more than one element array
    {
        pivot = arr[low];
        i = low;
        j = high;

        while (i < j)
        {
            while (arr[i] <= pivot && i < high)
                i++;

            while (arr[j] > pivot)
                j--;

            if (i < j)
            {
                temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }

        temp = arr[low];
        arr[low] = arr[j];
        arr[j] = temp;

        quickSort(low, j - 1);
        quickSort(j + 1, high);
    }
}
void merge(int start, int mid, int end)
{
    int sortedArr[end - start + 1];

    int i = start;
    int j = mid + 1;
    int m = 0;
    int k;

    while (i <= mid && j <= end)
    {
        if (arr[i] < arr[j])
        {
            sortedArr[m] = arr[i];
            i++;
        }
        else
        {
            sortedArr[m] = arr[j];
            j++;
        }

        m++;
    }

    while (i <= mid)
    {
        sortedArr[m] = arr[i];
        i++;
        m++;
    }

    while (j <= end)
    {
        sortedArr[m] = arr[j];
        j++;
        m++;
    }

    for (k = start, m = 0; k <= end; k++, m++)
    {
        arr[k] = sortedArr[m];
    }
}

void mergeSort(int start, int end)
{
    int mid;

    if (start < end)
    {
        mid = (start + end) / 2;

        mergeSort(start, mid);
        mergeSort(mid + 1, end);

        merge(start, mid, end);
    }
}

void linearSearch()
{
    int key, i, found = 0;

    printf("Enter element to search: ");
    scanf("%d", &key);

    for (i = 0; i < n; i++)
    {
        if (arr[i] == key)
        {
            printf("Element found at position %d\n", i + 1);
            found = 1;
            break;
        }
    }

    if (found == 0)
        printf("Element not found\n");
}

void binarySearch()
{
    int key, low = 0, high = n - 1, mid;

    printf("Enter element to search: ");
    scanf("%d", &key);

    while (low <= high)
    {
        mid = (low + high) / 2;

        if (arr[mid] == key)
        {
            printf("Element found at position %d\n", mid + 1);
            return;
        }
        else if (key < arr[mid])
            high = mid - 1;
        else
            low = mid + 1;
    }

    printf("Element not found\n");
}
int main()
{
    int choice, sorted = 0;   // sorted = 1 only after the array has been sorted

    do
    {
        printf("\n===== MENU =====\n");
        printf("1. Read array\n");
        printf("2. Display array\n");
        printf("3. Selection sort\n");
        printf("4. Bubble sort\n");
        printf("5. Insertion sort\n");
        printf("6. Quick sort\n");
        printf("7. Merge sort\n");
        printf("8. Linear search\n");
        printf("9. Binary search\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        // all options except Read and Exit need data in the array
        if (n == 0 && choice >= 2 && choice <= 9)
        {
            printf("Array is empty! Read the array first (option 1).\n");
            continue;
        }

        switch (choice)
        {
        case 1:
            readArray();
            sorted = 0;
            break;

        case 2:
            display();
            break;

        case 3:
            selectionSort();
            sorted = 1;
            printf("Sorted using selection sort.\n");
            break;

        case 4:
            bubblesort();
            sorted = 1;
            printf("Sorted using bubble sort.\n");
            break;

        case 5:
            insertionSort();
            sorted = 1;
            printf("Sorted using insertion sort.\n");
            break;

        case 6:
            quickSort(0, n - 1);
            sorted = 1;
            printf("Sorted using quick sort.\n");
            break;

        case 7:
            mergeSort(0, n - 1);
            sorted = 1;
            printf("Sorted using merge sort.\n");
            break;

        case 8:
            linearSearch();
            break;

        case 9:
            if (sorted)
                binarySearch();
            else
                printf("Binary search needs a sorted array. Sort it first.\n");
            break;

        case 0:
            printf("Exiting...\n");
            break;

        default:
            printf("Invalid choice!\n");
        }
    } while (choice != 0);

    return 0;
}