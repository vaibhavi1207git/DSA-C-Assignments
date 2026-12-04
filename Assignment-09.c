#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct StudentInfo
{
    int rollno;
    char name[50];
    int height; // stores the height of the AVL tree at this node
    struct StudentInfo *left;
    struct StudentInfo *right;
};
struct StudentInfo *root = NULL;
struct StackNode
{
    struct StudentInfo *student;
    struct StackNode *next;
};
struct QueueNode
{
    struct StudentInfo *student;
    struct QueueNode *next;
};
struct StackNode *top = NULL;
struct QueueNode *front = NULL;
struct QueueNode *rear = NULL;
void clearInput()
{ /// it repeatedly uses getchar() to read and discard characters until it reaches '\n' or EOF.so all remaining characters entered on that line are removed
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}
int validName(char name[])
{
    int i;
    if (name[0] == '\0') // first character \0 or not
        return 0;
    for (i = 0; name[i] != '\0'; i++) // till end of name
    {
        if (!((name[i] >= 'A' && name[i] <= 'Z') || (name[i] >= 'a' && name[i] <= 'z') || name[i] == ' ')) ////checks that name[i] contains only uppercase  lowercase  or a space if it contains anything else, ! makes the condition true and return 0 marks the name as invalid
            return 0;
    }
    return 1;
}
int readInteger(int *value) // value is a pointer to an integer depends upon how we call it
{
    int c;
    if (scanf("%d", value) != 1) // if scanf doesnot read one value
    {
        clearInput();
        return 0;
    }
    c = getchar(); // to read next chracter after integer
    if (c == '\n') // if c is enter input is valid  and only one integer entered
        return 1;
    while (c != '\n' && c != EOF) // jab tak enter yaa EOF nahi aata tab tak take input
        c = getchar();
    return 0;
}
int readName(char name[])
{
    int c;
    if (scanf(" %49[^\n]", name) != 1) // reads the complete name including spaces with maximum 49 characters
    {
        clearInput();
        return 0;
    }
    c = getchar(); // same logic as above
    if (c == '\n' && validName(name))
        return 1;
    while (c != '\n' && c != EOF)
        c = getchar();
    return 0;
}
int height(struct StudentInfo *node) // returns height
{
    if (node == NULL)
        return 0;
    return node->height;
}
int max(int a, int b) // is used to find the greater height between the left and right subtrees
{
    if (a > b)
        return a;
    return b;
}
int balanceFactor(struct StudentInfo *node)
{
    if (node == NULL)
        return 0;
    return height(node->left) - height(node->right); // balance factor = left height − right height
                                                     // 0 means both sides have equal height
    // 1 or -1 means the node is balanced
    // Greater than 1 or less than -1 means the node needs rebalancing
}
struct StudentInfo *createNode(int rollno, char name[]) //* coz it will return the address of newly created node
{
    struct StudentInfo *node;
    node = (struct StudentInfo *)malloc(sizeof(struct StudentInfo));
    if (node == NULL)
    {
        printf("Memory allocation failed\n");
        return NULL;
    }
    node->rollno = rollno; // node initialization
    strcpy(node->name, name);
    node->height = 1;
    node->left = NULL;
    node->right = NULL;
    return node;
}
struct StudentInfo *rightRotate(struct StudentInfo *y) // rotates the tree towards the right when it becomes unbalanced
                                                       // right rotation fixes a tree that is too heavy on the left side
{                                                      // takes node y and performs a right rotation
    struct StudentInfo *x;                             // a pointer to store the left child
    struct StudentInfo *temp;
    x = y->left;
    //if (x->right != NULL)
    //{
        temp = x->right;
        y->left = temp;
   // } 
      
    x->right = y;                                           // makes y the right child of x
                                                            //  saved subtree noe to the left of y
    y->height = 1 + max(height(y->left), height(y->right)); // update height now
    x->height = 1 + max(height(x->left), height(x->right)); // update heught now
    return x;                                               // returns x as the new root of this subtree
}
struct StudentInfo *leftRotate(struct StudentInfo *x) // similarly left rotate
{                                                     // Left rotation fixes a tree that is too heavy on the right side
    struct StudentInfo *y;
    struct StudentInfo *temp;
    y = x->right;
    //if (y->left != NULL)
    //{                      
        temp = y->left;
        x->right = temp;     
    //}
    y->left = x;        
                           
    x->height = 1 + max(height(x->left), height(x->right));
    y->height = 1 + max(height(y->left), height(y->right));
    return y;
}
void push(struct StudentInfo *student)
{
    struct StackNode *newNode;
    newNode = (struct StackNode *)malloc(sizeof(struct StackNode));
    if (newNode == NULL)
        return;
    newNode->student = student;
    newNode->next = top; // connects the new node to the previous top node
    top = newNode;
}
struct StudentInfo *pop()
{
    struct StackNode *temp;
    struct StudentInfo *student;
    if (top == NULL)
        return NULL;
    temp = top;
    student = temp->student;
    top = top->next;
    free(temp);
    return student;
}
void clearStack() // repeatedly calls pop() until the stack becomes empty
{
    while (top != NULL)
        pop();
}
void enqueue(struct StudentInfo *student)
{
    struct QueueNode *newNode;
    newNode = (struct QueueNode *)malloc(sizeof(struct QueueNode));
    if (newNode == NULL)
        return;
    newNode->student = student;
    newNode->next = NULL;
    if (rear == NULL)
    {
        front = newNode;
        rear = newNode;
    }
    else
    {
        rear->next = newNode;
        rear = newNode;
    }
}
struct StudentInfo *dequeue() // removes and returns the front student's pointer
{
    struct QueueNode *temp;
    struct StudentInfo *student;
    if (front == NULL)
        return NULL;
    temp = front;
    student = temp->student;
    front = front->next;
    if (front == NULL)
        rear = NULL;
    free(temp);
    return student;
}
void clearQueue()
{ // same
    while (front != NULL)
        dequeue();
}
struct StudentInfo *insertNode(int rollno, char name[]) // returns a pointer to the updated root of the tree
{
    struct StudentInfo *node;
    struct StudentInfo *newNode;
    struct StudentInfo *child; // a pointer to track the updated subtree
    int balance;               // balance factor
    node = root;
    clearStack();
    if (node == NULL) // if empty creates the first node and returns it
    {
        return createNode(rollno, name);
    }
    while (node != NULL) // finding position to insert
    {
        if (rollno < node->rollno) // left
        {
            push(node);
            node = node->left;
        }
        else if (rollno > node->rollno) // right
        {
            push(node);
            node = node->right;
        }
        else // executes when the roll number already exists
        {
            return root; // stops insertion and returns the existing tree's root
        }
    }
    newNode = createNode(rollno, name);
    if (newNode == NULL)
        return root;
    child = newNode;    // why child coz it tracks the subtree that will be connected to the parent nodes while moving back up the tree
    while (top != NULL) // until all saved ancestors have been processed
    {
        node = pop();
        if (child->rollno < node->rollno) // checks whether the updated subtree belongs on the left or right
            node->left = child;
        else
            node->right = child;
        node->height = 1 + max(height(node->left), height(node->right)); // update height
        balance = balanceFactor(node);
        if (balance > 1)
        {                                       // left concentrated
            if (balanceFactor(node->left) >= 0) // LL case where the left subtree is left-heavy or balanced
                                                // checks whether the left child is balanced or left-heavy
                node = rightRotate(node);
            else
            { // LR case where the left subtree is right-heavy
                node->left = leftRotate(node->left);
                node = rightRotate(node);
            }
        }

        else if (balance < -1)
        {                                        // right concentrated
            if (balanceFactor(node->right) <= 0) // RR right subtree is right heavy
                node = leftRotate(node);         // to left rotate
            else
            {                // RL  right subtree is left heavy
                node->right = rightRotate(node->right);
                node = leftRotate(node);
            }
        }
        child = node; // stores the updated subtree root after balancing
    }
    return child;
}
struct StudentInfo *searchNode(int rollno) // searching only
{
    struct StudentInfo *traverse;
    traverse = root;
    while (traverse != NULL)
    {
        if (rollno == traverse->rollno)
            return traverse;
        if (rollno < traverse->rollno)
            traverse = traverse->left;
        else
            traverse = traverse->right;
    }
    return NULL;
}
struct StudentInfo *minimumNode(struct StudentInfo *node) // smallest value
{                                                         // leftmost
    struct StudentInfo *traverse;
    traverse = node;
    while (traverse != NULL && traverse->left != NULL)
        traverse = traverse->left;
    return traverse;
}
void deleteAVL(int rollno) // Search → Find successor if needed → Delete → Reconnect → Update height → Balance using rotations → Free memory
{
    struct StudentInfo *node;
    struct StudentInfo *parent;
    struct StudentInfo *successor;
    struct StudentInfo *child;
    struct StudentInfo *subtree;
    int balance;
    node = root;
    clearStack();                                  // clear before using it
    while (node != NULL && node->rollno != rollno) // searches until the roll number is found or the tree ends
    {
        push(node);
        if (rollno < node->rollno)
            node = node->left;
        else
            node = node->right;
    }
    if (node == NULL)
        return;
    if (node->left != NULL && node->right != NULL)
    { // node has two child
        push(node);
        successor = node->right; // access right subtree
        while (successor->left != NULL)
        { // moving left to find the smallest node in that subtree
            push(successor);
            successor = successor->left;
        }
        node->rollno = successor->rollno; // copy successor's data into node which is to be deleted
        strcpy(node->name, successor->name);
        node = successor;
    }
    // finding the child of the node being deleted
    if (node == NULL)
        return;
    child = NULL; // no child                     //find child(if it is there or not)
    if (node->left != NULL)
        child = node->left; // only left child
    else if (node->right != NULL)
        child = node->right; // only right child

    // reconnecting the tree after deletion
    if (top == NULL)
    {
        root = child; // node is root (no parent in stack)
    }
    else
    { // deleted node has parent
        parent = pop();
        if (parent->left == node) // checks whether the deleted node was the parent's left child
            parent->left = child; // connects the parent's left pointer to the replacement child
        else                      // already we did child=NULL, so when parent.right/left executes it returns NULL so that leaf node is deleted
            parent->right = child;
        subtree = child; // tree which is changed after deletion so we can rebalance

        // updating height and checking balance
        while (1)
        {
            parent->height = 1 + max(height(parent->left), height(parent->right));
            balance = balanceFactor(parent);
            if (balance > 1) // all same logic
            {
                if (balanceFactor(parent->left) >= 0)
                    parent = rightRotate(parent);
                else
                {
                    parent->left = leftRotate(parent->left);
                    parent = rightRotate(parent);
                }
            }
            else if (balance < -1)
            {
                if (balanceFactor(parent->right) <= 0)
                    parent = leftRotate(parent);
                else
                {
                    parent->right = rightRotate(parent->right);
                    parent = leftRotate(parent);
                }
            }
            subtree = parent; // after rotation parent changed so we need to update subtree
            if (top == NULL)
                break;
            parent = pop();
            if (subtree->rollno < parent->rollno)
                parent->left = subtree;
            else
                parent->right = subtree;
        }
        root = subtree; // final subtree is root of avl
    }
    free(node);
}
void inorder(struct StudentInfo *node)
{
    struct StudentInfo *temp;

    clearStack();
    temp = node;

    while (temp != NULL || top != NULL)
    {
        if (temp != NULL)
        {
            push(temp);
            temp = temp->left;
        }
        else
        {
            temp = pop();
            printf("Roll No: %d  Name: %s\n", temp->rollno, temp->name);
            temp = temp->right;
        }
    }
}
void preorder(struct StudentInfo *node)
{
    struct StudentInfo *temp;
    clearStack();
    if (node == NULL)
        return;
    push(node);
    while (top != NULL)
    {
        temp = pop();
        printf("Roll No: %d  Name: %s\n", temp->rollno, temp->name);
        if (temp->right != NULL)
            push(temp->right);
        if (temp->left != NULL)
            push(temp->left);
    }
}
void postorder(struct StudentInfo *node)
{
    struct StudentInfo *temp;
    struct StackNode *secondTop;
    struct StackNode *newNode;
    clearStack();
    secondTop = NULL;
    if (node == NULL)
        return;
    push(node);
    while (top != NULL)
    {
        temp = pop();
        newNode = (struct StackNode *)malloc(sizeof(struct StackNode));
        if (newNode == NULL)
            return;
        newNode->student = temp;
        newNode->next = secondTop;
        secondTop = newNode;
        if (temp->left != NULL)
            push(temp->left);
        if (temp->right != NULL)
            push(temp->right);
    }
    while (secondTop != NULL)
    {
        temp = secondTop->student;
        newNode = secondTop;
        secondTop = secondTop->next;
        free(newNode);
        printf("Roll No: %d  Name: %s\n", temp->rollno, temp->name);
    }
}
void breadthFirst()
{
    struct StudentInfo *temp;
    clearQueue();
    if (root == NULL)
        return;
    enqueue(root);
    while (front != NULL)
    {
        temp = dequeue();
        printf("Roll No: %d  Name: %s\n", temp->rollno, temp->name);
        if (temp->left != NULL)
            enqueue(temp->left);
        if (temp->right != NULL)
            enqueue(temp->right);
    }
}
void depthFirst()
{
    struct StudentInfo *temp;
    clearStack();
    if (root == NULL)
        return;
    push(root);
    while (top != NULL)
    {
        temp = pop();
        printf("Roll No: %d  Name: %s\n", temp->rollno, temp->name);
        if (temp->right != NULL)
            push(temp->right);
        if (temp->left != NULL)
            push(temp->left);
    }
}
void updateStudent(int rollno, char name[])
{
    struct StudentInfo *node;
    node = searchNode(rollno);
    if (node == NULL)
        printf("Roll number not found\n");
    else
    {
        strcpy(node->name, name);
        printf("Name updated successfully\n");
    }
}
void deleteStudent(int rollno)
{
    if (searchNode(rollno) == NULL)
        printf("Roll number not found\n");
    else
    {
        deleteAVL(rollno);
        printf("Student deleted successfully\n");
    }
}
int main()
{
    int n, choice, i, attempts, valid, exitProgram, duplicate; // checks whether a roll number already exists
    int rollno, newRollno;
    char name[50];
    valid = 0; // 1 means valid input, 0 means invalid/not yet valid
    for (attempts = 1; attempts <= 3 && valid == 0; attempts++)
    {
        printf("Enter number of students: ");
        if (readInteger(&n) == 1 && n > 0 && n <= 10)
            valid = 1;
        else
            printf("Invalid input! Attempt %d of 3\n", attempts);
    }
    if (valid == 0)
    {
        printf("3 attempts completed. Program ended.\n");
        return 0;
    }
    i = 0;
    while (i < n)
    {
        printf("\nEnter details of student %d\n", i + 1);
        valid = 0;
        for (attempts = 1; attempts <= 3 && valid == 0; attempts++)
        { // max 3 attempts and input has not become valid yet
            printf("Enter roll number: ");
            if (readInteger(&rollno) == 1 && rollno > 0)
                valid = 1;
            else
                printf("Invalid roll number! Enter an integer.\n", attempts);
        }
        if (valid == 0)
        {
            printf("3 attempts completed. Please enter Student %d again.\n", i + 1);
        }
        else
        {
            duplicate = 0;
            if (searchNode(rollno) != NULL)
                duplicate = 1;
            if (duplicate == 1)
            {
                printf("Roll number already exists. Student not created.\n");
            }
            else
            {
                valid = 0;
                for (attempts = 1; attempts <= 3 && valid == 0; attempts++)
                {
                    printf("Enter name: ");
                    if (readName(name) == 1)
                        valid = 1;
                    else
                        printf("Invalid name! \n", attempts);
                }
                if (valid == 0)
                {
                    printf("3 attempts completed. Please enter Student %d again.\n", i + 1);
                }
                else
                {
                    root = insertNode(rollno, name); // Why is root = important? Rotations during insertion can change which node is at the top of the tree. Updating root ensures the program keeps the correct tree root
                    printf("Student created successfully\n");
                    i++;
                }
            }
        }
    }
    exitProgram = 0;
    while (exitProgram == 0) // means keep displaying the menu
    {
        printf("\n1. Create\n");
        printf("2. Inorder\n");
        printf("3. Preorder\n");
        printf("4. Postorder\n");
        printf("5. BFS\n");
        printf("6. DFS\n");
        printf("7. Update\n");
        printf("8. Delete\n");
        printf("9. Exit\n");
        valid = 0;
        for (attempts = 1; attempts <= 3 && valid == 0; attempts++)
        {
            printf("Enter your choice: ");
            if (readInteger(&choice) == 1 && choice >= 1 && choice <= 9)
                valid = 1;
            else
                printf("Invalid input! Attempt %d of 3\n", attempts);
        }
        if (valid == 0)
        {
            printf("3 attempts completed. Program ended.\n");
            exitProgram = 1;
        }
        else if (choice == 1)
        {
            valid = 0;
            for (attempts = 1; attempts <= 3 && valid == 0; attempts++)
            {
                printf("Enter roll number: ");
                if (readInteger(&rollno) == 1 && rollno > 0)
                    valid = 1;
                else
                    printf("Invalid roll number! Attempt %d of 3\n", attempts);
            }
            if (valid == 0)
            {
                printf("3 attempts completed. Create cancelled.\n");
            }
            else if (searchNode(rollno) != NULL)
            {
                printf("Roll number already exists. Student not created.\n");
            }
            else
            {
                valid = 0;
                for (attempts = 1; attempts <= 3 && valid == 0; attempts++)
                {
                    printf("Enter name: ");
                    if (readName(name) == 1)
                        valid = 1;
                    else
                        printf("Invalid name! Attempt %d of 3\n", attempts);
                }
                if (valid == 0)
                    printf("3 attempts completed. Create cancelled.\n");
                else
                {
                    root = insertNode(rollno, name);
                    printf("Student created successfully\n");
                }
            }
        }
        else if (choice == 2)
        {
            if (root == NULL)
                printf("Tree is empty\n");
            else
            {
                printf("\nInorder Traversal:\n");
                inorder(root);
            }
        }
        else if (choice == 3)
        {
            if (root == NULL)
                printf("Tree is empty\n");
            else
            {
                printf("\nPreorder Traversal:\n");
                preorder(root);
            }
        }
        else if (choice == 4)
        {
            if (root == NULL)
                printf("Tree is empty\n");
            else
            {
                printf("\nPostorder Traversal:\n");
                postorder(root);
            }
        }
        else if (choice == 5)
        {
            if (root == NULL)
                printf("Tree is empty\n");
            else
            {
                printf("\nBreadth First Traversal:\n");
                breadthFirst();
            }
        }
        else if (choice == 6)
        {
            if (root == NULL)
                printf("Tree is empty\n");
            else
            {
                printf("\nDepth First Traversal:\n");
                depthFirst();
            }
        }
        else if (choice == 7)
        {
            if (root == NULL)
            {
                printf("Tree is empty\n");
            }
            else
            {
                valid = 0;
                for (attempts = 1; attempts <= 3 && valid == 0; attempts++)
                {
                    printf("Enter roll number to update: ");
                    if (readInteger(&rollno) == 1 && rollno > 0)
                        valid = 1;
                    else
                        printf("Invalid roll number! Attempt %d of 3\n", attempts);
                }
                if (valid == 0)
                {
                    printf("3 attempts completed. Update cancelled.\n");
                }
                else if (searchNode(rollno) == NULL)
                {
                    printf("Roll number not found\n");
                }
                else
                {
                    valid = 0;
                    for (attempts = 1; attempts <= 3 && valid == 0; attempts++)
                    {
                        printf("Enter new name: ");
                        if (readName(name) == 1)
                            valid = 1;
                        else
                            printf("Invalid name! Attempt %d of 3\n", attempts);
                    }
                    if (valid == 0)
                        printf("3 attempts completed. Update cancelled.\n");
                    else
                        updateStudent(rollno, name);
                }
            }
        }
        else if (choice == 8)
        {
            if (root == NULL)
            {
                printf("Tree is empty\n");
            }
            else
            {
                valid = 0;
                for (attempts = 1; attempts <= 3 && valid == 0; attempts++)
                {
                    printf("Enter roll number to delete: ");
                    if (readInteger(&rollno) == 1 && rollno > 0)
                        valid = 1;
                    else
                        printf("Invalid roll number! Attempt %d of 3\n", attempts);
                }
                if (valid == 0)
                    printf("3 attempts completed. Delete cancelled.\n");
                else
                    deleteStudent(rollno);
            }
        }
        else if (choice == 9)
        {
            printf("Program ended.\n");
            exitProgram = 1;
        }
    }
    return 0;
}