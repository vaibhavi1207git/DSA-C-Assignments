
#include <stdio.h>
#include <stdlib.h>

#define SIZE 10

struct Node
{
    int key;
    int value;
    struct Node *next;
};

struct Node *hashTable[SIZE] = {NULL};

// Hash Function
int hashFunction(int key)
{
    return (key % SIZE + SIZE) % SIZE;
}

// Insert
void insert(int key, int value)
{
    int index = hashFunction(key);
    struct Node *temp = hashTable[index];
    struct Node *newNode;

    // Check duplicate key
    while (temp != NULL)
    {
        if (temp->key == key)
        {
            printf("Key already exists.\n");
            return;
        }
        temp = temp->next;
    }

    newNode = malloc(sizeof(struct Node));

    newNode->key = key;
    newNode->value = value;
    newNode->next = hashTable[index];
    hashTable[index] = newNode;

    printf("Inserted successfully.\n");
}

// Search
void search(int key)
{
    int index = hashFunction(key);
    struct Node *temp = hashTable[index];

    while (temp != NULL)
    {
        if (temp->key == key)
        {
            printf("Key: %d Value: %d Index: %d\n",
                   temp->key, temp->value, index);
            return;
        }
        temp = temp->next;
    }

    printf("Key not found.\n");
}

// Update
void update(int oldKey, int newKey, int newValue)
{
    int oldIndex = hashFunction(oldKey);
    int newIndex = hashFunction(newKey);

    struct Node *temp = hashTable[oldIndex];
    struct Node *prev = NULL;
    struct Node *temp2;

    // Find old key
    while (temp != NULL && temp->key != oldKey)
    {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL)
    {
        printf("Key not found.\n");
        return;
    }

    // Check duplicate new key
    if (oldKey != newKey)
    {
        temp2 = hashTable[newIndex];

        while (temp2 != NULL)
        {
            if (temp2->key == newKey)
            {
                printf("New key already exists.\n");
                return;
            }
            temp2 = temp2->next;
        }

        // Remove node from old position
        if (prev == NULL)
            hashTable[oldIndex] = temp->next;
        else
            prev->next = temp->next;

        // Insert node at new position
        temp->key = newKey;
        temp->value = newValue;
        temp->next = hashTable[newIndex];
        hashTable[newIndex] = temp;
    }
    else
    {
        // Only update value
        temp->value = newValue;
    }

    printf("Updated successfully.\n");
}

// Delete
void deleteKey(int key)
{
    int index = hashFunction(key);

    struct Node *temp = hashTable[index];
    struct Node *prev = NULL;

    while (temp != NULL)
    {
        if (temp->key == key)
        {
            if (prev == NULL)
                hashTable[index] = temp->next;
            else
                prev->next = temp->next;

            free(temp);
            printf("Deleted successfully.\n");
            return;
        }

        prev = temp;
        temp = temp->next;
    }

    printf("Key not found.\n");
}

// Display
void display()
{
    int i;
    struct Node *temp;

    for (i = 0; i < SIZE; i++)
    {
        printf("[%d] ", i);

        temp = hashTable[i];

        while (temp != NULL)
        {
            printf("(%d, %d) -> ", temp->key, temp->value);
            temp = temp->next;
        }

        printf("NULL\n");
    }
}

// Main Function
int main()
{
    int choice, key, value, newKey, newValue;

    while (1)
    {
        printf("\n1. Insert");
        printf("\n2. Search");
        printf("\n3. Update");
        printf("\n4. Delete");
        printf("\n5. Display");
        printf("\n6. Exit");

        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("Enter key and value: ");
                scanf("%d%d", &key, &value);
                insert(key, value);
                break;

            case 2:
                printf("Enter key to search: ");
                scanf("%d", &key);
                search(key);
                break;

            case 3:
                printf("Enter old key, new key and new value: ");
                scanf("%d%d%d", &key, &newKey, &newValue);
                update(key, newKey, newValue);
                break;

            case 4:
                printf("Enter key to delete: ");
                scanf("%d", &key);
                deleteKey(key);
                break;

            case 5:
                display();
                break;

            case 6:
                exit(0);

            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}
