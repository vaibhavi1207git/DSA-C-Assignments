// Assignment_6_CRUD on Binary Tree
#include <stdio.h>
#include <stdlib.h> //malloc(),free()
#include <string.h>
struct StudentInfo
{
    unsigned int rollno; // non-negative integer values only if given does not throw error it converts negavtive value in unsigned int
    char name[50];       // maximum 49 characters can be stored because one character is reserved for '\0'.
    struct StudentInfo *left;
    struct StudentInfo *right;
};

struct StudentInfo *root = NULL; // a pointer named root that can store the address of a StudentInfo node

// Queue used for breadths first traversal and insertion
struct Queue                          // defines structure only
{
    struct Queue *data[10]; // array of ten pointers each pointer can store the address of a StudentInfo node.
    int front;                    // front tells us which queue element should be removed next
    int rear;                     // rear tells us where the next element will be inserted
};

struct Queue queue = {{NULL}, 0, 0}; // creates one queue variable named queue and initializes its state

// Stack for iterative traversals
struct StudentInfo *stack[10];
int top = -1;             // topmost element

// validation part
void clearInput()
{
    while (getchar() != '\n')
        ; // removes the remaining characters from the input buffer until the newline character is found
}

int queueempty()
{
    return queue.front == queue.rear; // itself produces either 1 (true that is empty) or 0 (false that is not empty)
}

int validName(char *name)
{
    int i;

    if (name[0] == '\0') // first character is \0 or not .'\0' tells C that the string ends here
        return 0;

    for (i = 0; name[i] != '\0'; i++) // stops when '\0' is reached
    {
        if (!((name[i] >= 'A' && name[i] <= 'Z') || (name[i] >= 'a' && name[i] <= 'z') || name[i] == ' ')) // checks that name[i] contains only uppercase lowercase or a space if it contains anything else, ! makes the condition true and return 0 marks the name as invalid
        {
            return 0;
        }
    }

    return 1; // valid
}

void enqueue(struct StudentInfo *node) // adds a node pointer into the queue
{                                      // node is a pointer that stores the address of a StudentInfo node
    if (queue.rear < 10)           //if the queue has space insert the node     
    {
        queue.data[queue.rear] = node; //insertion queue.rear is cuurnt position to insert
        queue.rear++;
    }
}

struct StudentInfo *dequeue() //star becoz we are returning the address of the node, not the entire node
{
    struct StudentInfo *temp; // a temporary pointer variable to store the removed node's address

    if (queueempty())
        return NULL;

    temp = queue.data[queue.front]; //gets the node at the front of the queue and stores its address in temp
    queue.front++;

    return temp; // returns the removed node's address
}

// Inserts nodes level by level using a queue (BFS)
void addNode(unsigned int rollno, char *name)
{
    struct StudentInfo *node; //pointer for the new node
    struct StudentInfo *temp;  // pointer for a temporary node used during traversa

    node = (struct StudentInfo *)malloc(sizeof(struct StudentInfo)); //memory allocation to new node

    if (node == NULL) // checking allocation
    {
        printf("Memory allocation failed\n");
        return;
    }

    node->rollno = rollno;        //stores values in new node
    strcpy(node->name, name);

    node->left = NULL;           // initially new node ,no child
    node->right = NULL;

    if (root == NULL)         //if tree empty new node becomes root node
    {
        root = node;
        return;
    }

    queue.front = 0;     //reseting before traversal
    queue.rear = 0;

    enqueue(root);

    while (!queueempty())
    {
        temp = dequeue();

        if (temp->left == NULL)
        {
            temp->left = node;
            return;
        }
        else
            enqueue(temp->left); //the left child is added to the queue to check later

        if (temp->right == NULL)
        {
            temp->right = node;
            return;
        }
        else
            enqueue(temp->right);
    }
}

// Level order display
void display()
{
    struct StudentInfo *node;   //a pointer node to store the address of the node removed from the queue

    if (root == NULL)
    {
        printf("Tree is empty\n");
        return;
    }

    queue.front = 0; // reset queue
    queue.rear = 0;

    enqueue(root);

    while (!queueempty())
    {
        node = dequeue();

        printf("Roll No: %u  Name: %s\n", node->rollno, node->name); //%u unsigned int

        if (node->left != NULL)
            enqueue(node->left);

        if (node->right != NULL)
            enqueue(node->right);
    }
}

// Recursive traversals
void inorder(struct StudentInfo *node) // L-N-R
{
    if (node != NULL)
    {
        inorder(node->left);

        printf("Roll No: %u, Name: %s\n", node->rollno, node->name);

        inorder(node->right);
    }
}

void preorder(struct StudentInfo *node) // N-L-R
{
    if (node != NULL)
    {
        printf("Roll No: %u, Name: %s\n", node->rollno, node->name);

        preorder(node->left);
        preorder(node->right);
    }
}

void postorder(struct StudentInfo *node) // L-R-N
{
    if (node != NULL)
    {
        postorder(node->left);
        postorder(node->right);

        printf("Roll No: %u, Name: %s\n", node->rollno, node->name);
    }
}

// Push operation for iterative traversals
void push(struct StudentInfo *node)
{
    if (top == 9)
    {
        printf("Stack is full\n");
        return;
    }

    top++;
    stack[top] = node; //stores the node's address in the stack
}

// Pop operation for iterative traversals
struct StudentInfo *pop()
{
    struct StudentInfo *node;

    if (top == -1) // the stack is empty
        return NULL;

    node = stack[top];

    top--; // moves the top one position down

    return node;
}

// Iterative inorder traversal
void inorderIterative() //L-N-R
{
    struct StudentInfo *node = root;

    top = -1;                     // reset stack before traversal

    while (node != NULL || top != -1)
    {
        while (node != NULL)
        {
            push(node);           // pushes current node
            node = node->left;    // moves to left child
        }

        node = pop();             // gets node from stack
        printf("Roll No: %u, Name: %s\n", node->rollno, node->name);

        node = node->right;       // moves to right child
    }
}

// Iterative preorder traversal
void preorderIterative() //N-L-R
{
    struct StudentInfo *node;

    if (root == NULL)
        return;

    top = -1;                     // reset stack before traversal

    push(root);                   // push root first

    while (top != -1)
    {
        node = pop();             // gets top node

        printf("Roll No: %u, Name: %s\n", node->rollno, node->name);

        if (node->right != NULL)
            push(node->right);    // push right first

        if (node->left != NULL)
            push(node->left);     // push left after right
    }
} //Why right first ,coz stack follows LIFO so left must come out first

// Iterative postorder traversal
void postorderIterative() //L-R-N
{
    struct StudentInfo *node;
    struct StudentInfo *stack2[10];
    int top2 = -1;

    if (root == NULL)
        return;

    top = -1;                     // reset main stack
    push(root);

    while (top != -1)
    {
        node = pop();             // gets node from main stack
        stack2[++top2] = node;    // stores node in second stack

        if (node->left != NULL)
            push(node->left);     // push left child

        if (node->right != NULL)
            push(node->right);    // push right child
    }

    while (top2 != -1)
    {
        node = stack2[top2--];    // gets node from second stack
        printf("Roll No: %u, Name: %s\n", node->rollno, node->name);
    }
}

// Update
void update(unsigned int rollno, char name[])
{
    struct StudentInfo *node; // pointer to store the address of the node removed from queue

    if (root == NULL)
    {
        printf("Tree is empty\n");
        return;
    }

    queue.front = 0; // reset queue before starting traversal
    queue.rear = 0;
    enqueue(root);   // start searching from root

    while (!queueempty())
    {
        node = dequeue(); // gets the next node from the queue

        if (node->rollno == rollno) // checks whether roll number matches
        {
            strcpy(node->name, name); // replaces old name with new name
            printf("Name updated successfully\n");
            return; // update is completed, so function ends
        }

        if (node->left != NULL)
            enqueue(node->left); // add left child to check later

        if (node->right != NULL)
            enqueue(node->right); // add right child to check later
    }

    printf("Roll number not found\n"); // roll number was not present in tree
}

// Deletes a node by replacing it with the last level-order node
void deleteNode(unsigned int rollno)
{
    struct StudentInfo *child;      // pointer used to search for the required node
    struct StudentInfo *parent;     // stores current node during second traversal
    struct StudentInfo *last;       // stores the last node in level-order
    struct StudentInfo *lastParent; // stores the parent of the last node
    struct StudentInfo *found;      // stores the node that should be deleted

    if (root == NULL)
    {
        printf("Tree is empty\n");
        return;
    }

    queue.front = 0; // reset queue before searching
    queue.rear = 0;
    enqueue(root);   // start level-order traversal from root

    found = NULL; // initially assume the required node is not found

    while (!queueempty())
    {
        child = dequeue(); // gets the next node from the queue

        if (child->rollno == rollno) // checks whether roll number matches
        {
            found = child; // store the address of the node to be deleted
            break;          // node is found, so stop searching
        }

        if (child->left != NULL)
            enqueue(child->left); // add left child to check later

        if (child->right != NULL)
            enqueue(child->right); // add right child to check later
    }

    if (found == NULL) // if required node was not found
    {
        printf("Roll number not found\n");
        return;
    }

    // special case - tree contains only one node
    if (found == root && root->left == NULL && root->right == NULL)
    {
        root = NULL; // tree becomes empty
        free(found); // release memory of the deleted node
        printf("Node deleted successfully\n");
        return;
    }

    // finding the last node in level-order
    queue.front = 0; // reset the queue
    queue.rear = 0;
    enqueue(root); // start level-order traversal again from root

    last = root;       // initially assume root is the last node
    lastParent = NULL; // parent of last node is not known yet

    while (!queueempty())
    {
        parent = dequeue(); // gets the next node from the queue

        last = parent; // this node becomes the current last node

        if (parent->left != NULL) // check whether left child exists
        {
            lastParent = parent;      // store its parent
            enqueue(parent->left);    // add left child to the queue
        }

        if (parent->right != NULL) // check whether right child exists
        {
            lastParent = parent;       // store its parent
            enqueue(parent->right);   // add right child to the queue
        }
    }

    // copy the last node's data into the node to be deleted
    found->rollno = last->rollno;
    strcpy(found->name, last->name);

    // remove the last node from its parent's link
    if (lastParent->right == last) // checks whether last is the right child
        lastParent->right = NULL;
    else
        lastParent->left = NULL; // otherwise last is the left child

    free(last); // release memory of the last node
    printf("Node deleted successfully\n");
}

int main()
{
    int n, choice, i;
    unsigned int rollno;
    char name[50];
    int attempts;
    char extra; // stores an extra character entered by the user to detect input such as 12abc or 12 3

    for (attempts = 1; attempts <= 3; attempts++)
    {
        printf("Enter number of students: ");

        if (scanf("%d%c", &n, &extra) == 2 &&extra == '\n' &&n > 0 &&n <= 10)
            break;

        // if %c already reads '\n', clearInput() is not needed.
        // calling it again may make the program wait for another Enter.

        if (extra != '\n') // if it is a space or any other character, extra input is still present
            clearInput();  // so clearInput() is needed to remove the remaining input from the buffer

        printf("Invalid input! Enter number of students between 1 to 10.\n", attempts);
    }

    if (attempts > 3)
    {
        printf("3 attempts completed. Program ended.\n");
        return 0;
    }

    for (i = 0; i < n; i++)
    {
        printf("\nEnter details of student %d\n", i + 1);

        for (attempts = 1; attempts <= 3; attempts++)
        {
            printf("Enter roll number: ");

            if (scanf("%u%c", &rollno, &extra) == 2 &&
                extra == '\n' &&
                rollno > 0)
                break;

            if (extra != '\n')
                clearInput();

            printf("Invalid roll number! Enter a integer value.\n", attempts);
        }

        if (attempts > 3)
        {
            printf("3 attempts completed. Student not inserted.\n");
            continue;
        }

        for (attempts = 1; attempts <= 3; attempts++)
        {
            printf("Enter name: ");

            if (scanf(" %49[^\n]", name) == 1) // %49[^\n] reads up to 49 characters until Enter (\n) is found.
                                               // it allows spaces inside the name
            {
                extra = getchar();

                if (extra == '\n' && validName(name))
                    break; // If the name is valid, stop the name-input loop
            }

            clearInput();

            printf("Invalid name! Please enter a valid name.\n", attempts);
        }

        if (attempts > 3)
        {
            printf("3 attempts completed. Student not inserted.\n");
            continue;
        }

        addNode(rollno, name);

        printf("Student inserted successfully\n");
    }

    while (1)
    {
        printf("\n1. Insert\n");
        printf("2. Recursive Display\n");
        printf("3. Iterative Display\n");
        printf("4. Update\n");
        printf("5. Delete\n");
        printf("6. Exit\n");

        for (attempts = 1; attempts <= 3; attempts++)
        {
            printf("Enter your choice: ");

            if (scanf("%d%c", &choice, &extra) == 2 &&extra == '\n' &&choice >= 1 &&choice <= 6)
                break;

            if (extra != '\n')
                clearInput();

            printf("Invalid choice! Please enter a number from 1 to 6\n", attempts);
        }

        if (attempts > 3)
        {
            printf("3 attempts completed. Program ended.\n");
            break;
        }

        switch (choice)
        {
        case 1:

            for (attempts = 1; attempts <= 3; attempts++)
            {
                printf("Enter roll number: ");

                if (scanf("%u%c", &rollno, &extra) == 2 &&
                    extra == '\n' &&
                    rollno > 0)
                    break;

                clearInput();

                printf("Invalid roll number! \n", attempts);
            }

            if (attempts > 3)
            {
                printf("3 attempts completed. Insert cancelled.\n");
                break;
            }

            for (attempts = 1; attempts <= 3; attempts++)
            {
                printf("Enter name: ");

                if (scanf(" %49[^\n]", name) == 1)
                {
                    extra = getchar();

                    if (extra == '\n' && validName(name))
                        break;
                }

                clearInput();

                printf("Invalid name! Attempt %d of 3\n", attempts);
            }

            if (attempts > 3)
            {
                printf("3 attempts completed. Insert cancelled.\n");
                break;
            }

            addNode(rollno, name);

            printf("Student inserted successfully\n");

            break;

        case 2:

            if (root == NULL)
            {
                printf("Tree is empty\n");
                break;
            }

            printf("\n--- LEVEL ORDER (QUEUE) ---\n");

            display();

            printf("\n--- INORDER (RECURSIVE) ---\n");

            inorder(root);

            printf("\n--- PREORDER (RECURSIVE) ---\n");

            preorder(root);

            printf("\n--- POSTORDER (RECURSIVE) ---\n");

            postorder(root);

            break;

        case 3:

            if (root == NULL)
            {
                printf("Tree is empty\n");
                break;
            }

            printf("\n--- LEVEL ORDER (QUEUE) ---\n");

            display();

            printf("\n--- INORDER (ITERATIVE) ---\n");

            inorderIterative();

            printf("\n--- PREORDER (ITERATIVE) ---\n");

            preorderIterative();

            printf("\n--- POSTORDER (ITERATIVE) ---\n");

            postorderIterative();

            break;

        case 4:

            if (root == NULL)
            {
                printf("Tree is empty\n");
                break;
            }

            for (attempts = 1; attempts <= 3; attempts++)
            {
                printf("Enter roll number to update: ");

                if (scanf("%u%c", &rollno, &extra) == 2 &&
                    extra == '\n' &&
                    rollno > 0)
                    break;

                clearInput();

                printf("Invalid roll number! \n", attempts);
            }

            if (attempts > 3)
            {
                printf("3 attempts completed. Update cancelled.\n");
                break;
            }

            for (attempts = 1; attempts <= 3; attempts++)
            {
                printf("Enter new name: ");

                if (scanf(" %49[^\n]", name) == 1)
                {
                    extra = getchar();

                    if (extra == '\n' && validName(name))
                        break;
                }

                clearInput();

                printf("Invalid name! Attempt %d of 3\n", attempts);
            }

            if (attempts > 3)
            {
                printf("3 attempts completed. Update cancelled.\n");
                break;
            }

            update(rollno, name);

            break;

        case 5:

            if (root == NULL)
            {
                printf("Tree is empty\n");
                break;
            }

            for (attempts = 1; attempts <= 3; attempts++)
            {
                printf("Enter roll number to delete: ");

                if (scanf("%u%c", &rollno, &extra) == 2 &&
                    extra == '\n' &&
                    rollno > 0)
                    break;

                clearInput();

                printf("Invalid roll number! Attempt %d of 3\n", attempts);
            }

            if (attempts > 3)
            {
                printf("3 attempts completed. Delete cancelled.\n");
                break;
            }

            deleteNode(rollno);

            break;

        case 6:

            printf("Program ended.\n");

            return 0;
        }
    }

    return 0;
}