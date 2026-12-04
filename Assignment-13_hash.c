#include <stdio.h>
#include <stdlib.h>

#define SIZE 10

struct Node 
{
    int key;
    int value;
    struct Node *next;
};

struct Node *hashTable[SIZE] = {NULL};    //creating hash table

void clearInput() 
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int readInteger(int *value) 
{
    int c;

    if (scanf("%d", value) != 1) 
    {
        clearInput();
        return 0;
    }

    c = getchar();

    if (c == '\n' || c == EOF)
        return 1;

    while (c != '\n' && c != EOF)
        c = getchar();

    return 0;
}

int inputInteger(char *message, int *value) 
{
    int attempts, valid = 0;
    for (attempts = 1; attempts <= 3 && valid == 0; attempts++) 
    {
        printf("%s", message);
        if (readInteger(value) == 1)
            valid = 1;
        else
            printf("Invalid input! Please enter the correct input.");
    }
    if (valid == 0)
        printf("3 attempts completed. Operation cancelled.\n");
    return valid;
}

int hashFunction(int key) 
{
    if(key % 5 == 0) {                      //  to demostrate more collisions
        return 9;
    }
    return ((key % SIZE) + SIZE) % SIZE;          //+ size to handle negative keys so that index should be obtained between 0 to 9 only
}

struct Node *findNode(int key)  // search given key and return address of that node
{
    struct Node *temp = hashTable[hashFunction(key)];    //h[] gives the address of the first node of that ll  so temp will point ot first node in that ll
    while (temp != NULL)   // traversing whole thru ll
    {
        if (temp->key == key)
            return temp;          //key found
        temp = temp->next;        //if not found move to neext
    }
    return NULL;
}

void insert(int key, int value) 
{
    int index = hashFunction(key);    // getting index
    struct Node *newNode;

    if (findNode(key) != NULL) 
    {
        printf("Key already exists. Duplicate keys are not allowed.\n");
        return;
    }

    newNode = malloc(sizeof(struct Node));  //allocating memory
    if (newNode == NULL) 
    {
        printf("Memory allocation failed.\n");
        return;
    }

    newNode->key = key;
    newNode->value = value;
    newNode->next = hashTable[index];   // point current 1st node of that bucket
    hashTable[index] = newNode;         // makes new node the first node of that ll
    printf("Inserted successfully.\n");
}

void search(int key) 
{
    int index = hashFunction(key);   //find index
    struct Node *temp = findNode(key);           //get addresss

    if (temp != NULL)
        printf("Key: %d, Value: %d, Index: %d\n", temp->key, temp->value, index);
    else
        printf("Key not found.\n");
}

void deleteKey(int key) 
{
    int index = hashFunction(key);
    struct Node *temp = hashTable[index], *prev = NULL;

    while (temp != NULL)   // traversing thru ll
    {
        if (temp->key == key)  
        {
            if (prev == NULL)                   // means it is 1st node of that ll
                hashTable[index] = temp->next;   //make the next node  of temp as 1st node in that ll then delete
            else
                prev->next = temp->next;     //if not null add the address of next node to previous then delete

            free(temp);  
            printf("Deleted successfully.\n");
            return;
        }
        prev = temp;   
        temp = temp->next; 
    }
    printf("Key not found.\n");
}

void update(int oldKey, int newKey, int newValue) 
{
    int oldIndex, newIndex;
    struct Node *temp, *prev = NULL;

    oldIndex = hashFunction(oldKey); // got oldindex
    temp = hashTable[oldIndex];       // address of 1st node in that ll in temp

    while (temp != NULL && temp->key != oldKey)  //finding oldkey in that ll 
    {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) 
    {
        printf("Key not found. Update failed.\n");
        return;
    }
    // for value updation only
    if (oldKey != newKey && findNode(newKey) != NULL)  //oldKey != newKey is checked becoz if key is same then findNode() would find the existing node and incorrectly reject the update as a duplicate
    {
        printf("New key already exists. Update failed.\n");
        return;
    }

    if (oldKey == newKey) {
        temp->value = newValue;
        printf("Value updated successfully.\n");
        return;
    }
      // means both key and value we have to update
      //so we need to detach old node from that ll
    if (prev == NULL)      //means its the first node  
        hashTable[oldIndex] = temp->next;  //now old index will directly point to next node  and temp detached
    else
        prev->next = temp->next;        // prev point to next of temp and temp detached
  
    newIndex = hashFunction(newKey);     // find new index for new key
    temp->key = newKey;                  // asign values
    temp->value = newValue;
    temp->next = hashTable[newIndex];    //store address of 1st node in it
    hashTable[newIndex] = temp;           // make it the first node of that ll

    printf("Key and value updated successfully.\n");
}

void display() 
{
    int i, empty = 1;
    struct Node *temp;

    for (i = 0; i < SIZE; i++) 
    {
        if (hashTable[i] != NULL)
            empty = 0;
    }

    printf("\nHash Table:\n");

    for (i = 0; i < SIZE; i++) 
    {
        printf("[%d] ", i);
        temp = hashTable[i];

        while (temp != NULL) // printing all values of that ll
        {
            printf("(%d, %d) -> ", temp->key, temp->value);
            temp = temp->next;
        }
        printf("NULL\n");
    }

    if (empty)
        printf("Hash table is empty.\n");
}

int main() 
{
    int choice, key, value, newKey, newValue;
    int attempts, valid, exitProgram = 0;

    while (exitProgram == 0) 
    {
        printf("\n1. Insert\n");
        printf("2. Search\n");
        printf("3. Update\n");
        printf("4. Delete\n");
        printf("5. Display\n");
        printf("6. Exit\n");


        valid = 0;

        for (attempts = 1; attempts <= 3 && valid == 0; attempts++) {
            printf("Enter your choice: ");
            if (readInteger(&choice) == 1 && choice >= 1 && choice <= 6)
                valid = 1;
            else
                printf("Invalid input! Enter a correct Choice");
        }

        if (valid == 0) 
        {
            printf("3 attempts completed. Program ended.\n");
            exitProgram = 1;
        }
        else if (choice == 1) 
        {
            if (inputInteger("Enter key: ", &key) == 1 && inputInteger("Enter value: ", &value) == 1)
                insert(key, value);
        }
        else if (choice == 2) 
        {
            if (inputInteger("Enter key to search: ", &key) == 1)
                search(key);
        }
        else if (choice == 3) 
        {
            if (inputInteger("Enter old key: ", &key) == 1 && inputInteger("Enter new key: ", &newKey) == 1 &&inputInteger("Enter new value: ", &newValue) == 1)
                update(key, newKey, newValue);
        }
        else if (choice == 4) 
        {
            if (inputInteger("Enter key to delete: ", &key) == 1)
                deleteKey(key);
        }
        else if (choice == 5)
            display();
        else if (choice == 6) 
        {
            printf("Program ended.\n");
            exitProgram = 1;
        }
    }

    return 0;
}