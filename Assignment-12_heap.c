#include<stdio.h>
#define MAX 100

int maxHeap[MAX]; // stores the Max Heap
int minHeap[MAX]; // stores the Min Heap

int maxSize = 0, minSize = 0; // will count how many elements are currently present

void insertMax() // for max heap
{
    int value, i, parent, temp; // value stores the number entered by the user
                                // i stores the current array index
                                // parent stores the parent's index
                                // temp temporarily stores  value during swapping
    if (maxSize == MAX)
    {
        printf("Max Heap is full!\n");
        return;
    }

    printf("Enter value: ");
    scanf("%d", &value);
                                  //in 30,50,40 tree now inserting 60
    i = maxSize;               //i=3
    maxHeap[i] = value;        //60 on 3rd index
    maxSize++;                 //total elements 4 now

    while (i > 0)
{
    parent = (i - 1) / 2;           // get parents index ,standard formula

    if (maxHeap[parent] < maxHeap[i])     //comparing with parent
    {
        temp = maxHeap[parent];              //temp=30       
        maxHeap[parent] = maxHeap[i];          //parent position pe 60 now
        maxHeap[i] = temp;                    //i=3 pe 30

        i = parent;                          //i=1 ,where 60 is stored now
    }                                       //and continue
    else
        break;                             //stops if parent is already greater
}


  printf("Inserted into Max Heap.\n");
}


void deleteMax()                        //delete from max heap
{
    int i = 0, left, right, largest, temp;        //i=0 starts from the root
                                                   //left	stores the index of the left child
                                                 //right	Stores the index of the right child
                                                 //largest	Stores the index of the largest among the current node and its children
    
    if (maxSize == 0)                             
    {
        printf("Max Heap is empty!\n");
        return;
    }

    printf("Deleted: %d\n", maxHeap[0]);

    maxHeap[0] = maxHeap[maxSize - 1];      // move the last element to root, now 30 is root 
    maxSize--;                             //reduce max size means now array is 30,50,40  so largest element removed from heap
    // now to restore max heap rule
    while (1)                       //keep repeating until the code reaches break                      
    {
        left = (2 * i) + 1;       //get left child index
        right = (2 * i) + 2;      // get right child index
        largest = i;           // i=0 ,initially assumes that the current node is the largest

        if (left < maxSize && maxHeap[left] > maxHeap[largest])  // if left child is larger
            largest = left;                                     // larger becomes left 

        if (right < maxSize && maxHeap[right] > maxHeap[largest]) // if right
            largest = right;

                                                                    //so now becomes  largest=1 for our ex
        if (largest != i)        // swap if child is larger                                      
        {
            temp = maxHeap[i];                  //temp=30
            maxHeap[i] = maxHeap[largest];      //i=0 pe 50 i.e i=1
            maxHeap[largest] = temp;            //i=1 pe 30
            i = largest;                        //i=1
        }                                       
        else
            break;
    }
} 
void readMax()
{
    int i;

    if (maxSize == 0)
    {
        printf("Max Heap is empty!\n");
        return;
    }

    printf("Max Heap: ");

    for (i = 0; i < maxSize; i++)
        printf("%d ", maxHeap[i]);

    printf("\n");
}
void insertMin()                //whole same just comparision diff
{
    int value, i, parent, temp;

    if (minSize == MAX)
    {
        printf("Min Heap is full!\n");
        return;
    }

    printf("Enter value: ");
    scanf("%d", &value);

    if (value > 50)
    {
       i=0;  
       minHeap[0]=value;
       minsize++;
       return;

    }
    else
    {
        i = minSize;
        minHeap[i] = value;
        minSize++;
    
        while (i > 0)
       {
            parent = (i - 1) / 2;

            if (minHeap[parent] > minHeap[i])
            {
                temp = minHeap[parent];
                minHeap[parent] = minHeap[i];
                minHeap[i] = temp;

                i = parent;
            }
            else
                break;
        }
        
    }
    

    printf("Inserted into Min Heap.\n");
}
void deleteMin()
{
    int i = 0, left, right, smallest, temp;

    if (minSize == 0)
    {
        printf("Min Heap is empty!\n");
        return;
    }

    printf("Deleted: %d\n", minHeap[0]);

    minHeap[0] = minHeap[minSize - 1];
    minSize--;

    while (1)
    {
        left = 2 * i + 1;
        right = 2 * i + 2;
        smallest = i;

        if (left < minSize && minHeap[left] < minHeap[smallest])
            smallest = left;

        if (right < minSize && minHeap[right] < minHeap[smallest])
            smallest = right;

        if (smallest != i)
        {
            temp = minHeap[i];
            minHeap[i] = minHeap[smallest];
            minHeap[smallest] = temp;

            i = smallest;
        }
        else
            break;
    }
}
void readMin()
{
    int i;

    if (minSize == 0)
    {
        printf("Min Heap is empty!\n");
        return;
    }

    printf("Min Heap: ");

    for (i = 0; i < minSize; i++)
        printf("%d ", minHeap[i]);

    printf("\n");
}
int main()
{
    int choice;

    while (1)
    {
        printf("\n--- HEAP MENU ---");
        printf("\n1. Insert into Max Heap");
        printf("\n2. Delete from Max Heap");
        printf("\n3. Display Max Heap");
        printf("\n4. Insert into Min Heap");
        printf("\n5. Delete from Min Heap");
        printf("\n6. Display Min Heap");
        printf("\n7. Exit");

        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                insertMax();
                break;

            case 2:
                deleteMax();
                break;

            case 3:
                readMax();
                break;

            case 4:
                insertMin();
                break;

            case 5:
                deleteMin();
                break;

            case 6:
                readMin();
                break;

            case 7:
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }
}