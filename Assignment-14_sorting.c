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

void insertionSort()   // pick an element and place it at its right position
{
    int i, j, key;

    for (i = 1; i < n; i++)  // start from second element coz first element is already considered sorted
    {
        key = arr[i];          // store the element to be inserted
        j = i - 1;             // start comparing from previous element

        while (j >= 0 && arr[j] > key) // check whether previous elements are bigger than key
        {
            arr[j + 1] = arr[j];   // shift bigger elements one position right
            j--;                          // move to previous element
        }
        arr[j + 1] = key;          // place key at its correct position
    }
}
void quickSort(int low, int high)       // divide array around pivot and sort both parts
{
    int i, j, pivot, temp;

    if (low < high)             //means more than one element array
    {
        pivot = arr[low];       //consider first element as pivot
        i = low;
        j = high;

        while (i < j)
        {
            while (arr[i] <= pivot && i < high)
                i++;                                   //move i forward until bigger element is found

            while (arr[j] > pivot)
                j--;                        //move j backward until smaller element is found

            if (i < j)
            {
                temp = arr[i];  //swap 
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }

        temp = arr[low];        //place pivot at its correct position
        arr[low] = arr[j];
        arr[j] = temp;

        quickSort(low, j - 1);  //sort left part of pivot
        quickSort(j + 1, high);         //sort right 
    }
}
void merge(int start, int mid, int end)
{
    int sortedArr[end - start + 1]; // temporary array to store sorted elements from start to end

    int i = start;       // starting index of left part
    int j = mid + 1;     // starting index of right part
    int m = 0;           // index of temporary array
    int k;

    while (i <= mid && j <= end) // compare elements until one part gets completed
    {
        if (arr[i] < arr[j]) // check which element is smaller
        {
            sortedArr[m] = arr[i]; // copy smaller element from left part
            i++;                   // move to next element in left part
        }
        else
        {
            sortedArr[m] = arr[j]; // copy smaller element from right part
            j++;                   // move to next element in right part
        }

        m++; // move to next position in temporary array
    }

    while (i <= mid) // check if elements are remaining in left part
    {
        sortedArr[m] = arr[i]; // copy remaining elements from left part
        i++;                   // move to next element
        m++;                   // move to next position in temporary array
    }

    while (j <= end)                                       // check if elements are remaining in right part
    {
        sortedArr[m] = arr[j];                        // copy remaining elements from right part
        j++;                                             // move to next element
        m++;                                              // move to next position in temporary array
    }

    for (k = start, m = 0; k <= end; k++, m++) // traverse original array and temporary array
    {
        arr[k] = sortedArr[m]; // copy sorted elements  to original array
    }
}

void mergeSort(int start, int end)// divide the array into halves, sort them and merge them
{
    int mid;

    if (start < end) // check whether more than one element is present
    {
        mid = (start + end) / 2; // find middle index to divide the array

        mergeSort(start, mid);     // sort left half
        mergeSort(mid + 1, end);   // sort right half

        merge(start, mid, end);    // merge both sorted halves
    }
}

void linearSearch()
{
    int key, i, found = 0; // key stores element to search found checks whether element exists

    printf("Enter element to search: ");
    scanf("%d", &key); // read the element to be searched

    for (i = 0; i < n; i++)         // traverse the complete array
    {
        if (arr[i] == key) // check whether current element matches key
        {
            printf("Element found at position %d\n", i + 1); 
            found = 1; // mark element as found
            break;    // stop searching after finding the element
        }
    }

    if (found == 0) 
        printf("Element not found\n"); 
}

void binarySearch()  // divide the sorted array into half and search for the element
{
    int key, low = 0, high = n - 1, mid; // low and high represent starting and ending indexes

    printf("Enter element to search: ");
    scanf("%d", &key); 

    while (low <= high) // continue searching while search range is valid
    {
        mid = (low + high) / 2; // find middle index

        if (arr[mid] == key) // check whether middle element is key
        {
            printf("Element found at position %d\n", mid + 1); 
            return; 
        }
        else if (key < arr[mid]) // check if key is smaller than middle element
            high = mid - 1; // search in left half
        else
            low = mid + 1; // search in right half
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