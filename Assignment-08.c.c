#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct StudentInfo
{ // this whole strcture represents one node of bst
    unsigned int rollno;
    char name[50];
    struct StudentInfo *left;
    struct StudentInfo *right;
    int rightThread; // this tells us what the right pointer actually means
}; // rightThread == 0 then right=actual right child and if rightThread ==1 then right = inorder successor
   // a threaded BST can make the right pointer of a node point directly to its successor
struct StudentInfo *root = NULL; // creates a pointer called root initially tree is empty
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
void clearInput() // it repeatedly uses getchar() to read and discard characters until it reaches '\n' or EOF. so all remaining characters entered on that line are removed
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}
int validName(char name[])
{
    int i;
    if (name[0] == '\0')      //first character is\0 or not
        return 0;
    if (name[0] == ' ')        // if space is entered at first
        return 0;
    while (name[i] != '\0')// until name ends
    {
        if (!((name[i] >= 'A' && name[i] <= 'Z') || (name[i] >= 'a' && name[i] <= 'z') || name[i] == ' '))//checks that name[i] contains only uppercase  lowercase  or a space if it contains anything else, ! makes the condition true and return 0 marks the name as invalid
        {
            return 0;
        }

        i++;
    }

    return 1;
}
int readName(char name[])
{
    int i = 0;
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
        if (i < 49)
        {
            name[i] = ch;
            i++;
        }
        else               //if name exceed than 49 chars then remaining input is cleared and name is rejected
        {
            clearInput();
            return 0;
        }
    }
    name[i] = '\0';                   //adds string terminator
    return validName(name);
}
struct StudentInfo *searchNode(unsigned int rollno)      //performs BST searching
{                                                         // it returns a pointer to StudentInfo ot null if roll no isnt found
    struct StudentInfo *temp = root;  //start from root
    while (temp != NULL)
    {
        if (rollno == temp->rollno)
            return temp;
        if (rollno < temp->rollno)      //if input roll no is less than current trversing node then go left
            temp = temp->left;
        else                            //else go to right but first check
        {
            if (temp->rightThread == 1)    // means right isnt child its succesor so termintate the search
                temp = NULL;
            else                              //else go to actual right child
                temp = temp->right;
        }
    }
    return NULL;
}
void addNode(unsigned int rollno, char name[])
{
    struct StudentInfo *node;          //new node
    struct StudentInfo *temp;          //for traversal
    struct StudentInfo *parent;        //stores the previous node
    node = (struct StudentInfo *)malloc(sizeof(struct StudentInfo));
    if (node == NULL)
    {
        printf("Memory allocation failed\n");
        return;
    }
    node->rollno = rollno;             //initializing node
    strcpy(node->name, name);
    node->left = NULL;
    node->right = NULL;
    node->rightThread = 0;            // initialially right pointer considered actual right child
    if (root == NULL)
    {
        root = node;               // if tree empty new node becomes root node
        return;
    }
                              //finding insertion position
    temp = root;
    parent = NULL;
    while (temp != NULL)
    {
        parent = temp;              
        if (rollno < temp->rollno)       //less go to left
            temp = temp->left;
        else
        {
            if (temp->rightThread == 1)      // if 1 right pointer is a thread not a real child so stop searching
                temp = NULL;
            else
                temp = temp->right;         // right pointer is an actual right child so move right
        }
    }
    if (rollno < parent->rollno)        //inserting to left side if new roll no is smaller otherwise
    {
        node->right = parent;              //new node's right pointer is set to its inorder successor
        node->rightThread = 1;             //         50
                                           //        /
                                           //      30 ─────→ 50
                                          //      thread
        parent->left = node;              //parent ke left node me new node set kr diya 
    }
    else
    {
        node->right = parent->right;                //The new node (70) takes the parent's old right pointer coz We don't want to lose the parent's old right pointer. It might point to a successor or another node
        node->rightThread = parent->rightThread;     // uska thread status bhi copy krta hai
        parent->right = node;                      //parent right point ot new node
        parent->rightThread = 0;                   //parent's right is definitely an actual child now
    }                                                // but why copy?
                                                    //We copy the parent's old right pointer into the new node so that the existing inorder successor connection is not lost
}
struct StudentInfo *leftMost(struct StudentInfo *node) //returns left most node
{                                                         //in  BST the leftmost node has the smallest value in that subtree
    if (node == NULL)
        return NULL;
    while (node->left != NULL)             //keep moving left
        node = node->left;                      //moves to left child 
    return node;                             //gives left node
}
struct StudentInfo *inorderSuccessor(struct StudentInfo *node)         //returns next node in inorder
{
    if (node == NULL)             // no node no successor
        return NULL;
    if (node->rightThread == 1)       //check whether right pointer is thread 
        return node->right;
    else
        return leftMost(node->right);   //else finds the leftmost node in the right subtree 
}
void push(struct StudentInfo *student)
{
    struct StackNode *newNode;              //pointer to new stack node
    newNode = (struct StackNode *)malloc(sizeof(struct StackNode));
    if (newNode == NULL)
        return;
    newNode->student = student;            //stores the student pointer in the new stack node
    newNode->next = top;                   //connects the new node to the previous top
    top = newNode;
}
struct StudentInfo *pop()           //Removes and returns the top node from the stack
{
    struct StackNode *temp;
    struct StudentInfo *student;
    if (top == NULL)
        return NULL;
    temp = top;             
    student = temp->student; //save student pointer in it
    top = top->next;      //moves top to next stack node
    free(temp);          //release memory
    return student;       //return saved student pointer
}
void enqueue(struct StudentInfo *student)
{
    struct QueueNode *newNode;
    newNode = (struct QueueNode *)malloc(sizeof(struct QueueNode));
    if (newNode == NULL)
        return;
    newNode->student = student;        //storing daata in new node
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
struct StudentInfo *dequeue()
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
void clearStack()
{
    while (top != NULL)
        pop();
}
void clearQueue()
{
    while (front != NULL)
        dequeue();
}
void inorder(struct StudentInfo *node)
{
    struct StudentInfo *temp;
    clearStack();
    temp = node;
    while (temp != NULL || top != NULL)
    {
        while (temp != NULL)
        {
            push(temp);
            temp = temp->left;
        }
        temp = pop();
        printf("Roll No: %u  Name: %s\n", temp->rollno, temp->name);
        if (temp->rightThread == 1)
            temp = NULL;
        else
            temp = temp->right;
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
        printf("Roll No: %u  Name: %s\n", temp->rollno, temp->name);
        if (temp->rightThread == 0 && temp->right != NULL)
            push(temp->right);
        if (temp->left != NULL)
            push(temp->left);
    }
}
void postorder(struct StudentInfo *node)
{
    struct StudentInfo *temp;
    struct StackNode *secondTop = NULL;
    struct StackNode *newNode;
    clearStack();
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
        if (temp->rightThread == 0 && temp->right != NULL)
            push(temp->right);
    }
    while (secondTop != NULL)
    {
        temp = secondTop->student;
        newNode = secondTop;
        secondTop = secondTop->next;
        free(newNode);
        printf("Roll No: %u  Name: %s\n", temp->rollno, temp->name);
    }
}
void dfs(struct StudentInfo *node)
{
    struct StudentInfo *temp;
    clearStack();
    if (node == NULL)
        return;
    push(node);
    while (top != NULL)
    {
        temp = pop();
        printf("Roll No: %u  Name: %s\n", temp->rollno, temp->name);
        if (temp->rightThread == 0 && temp->right != NULL)
            push(temp->right);
        if (temp->left != NULL)
            push(temp->left);
    }
}
void bfs()
{
    struct StudentInfo *temp;
    clearQueue();
    if (root == NULL)
    {
        printf("Tree is empty\n");
        return;
    }
    enqueue(root);
    while (front != NULL)
    {
        temp = dequeue();
        printf("Roll No: %u  Name: %s\n", temp->rollno, temp->name);
        if (temp->left != NULL)
            enqueue(temp->left);
        if (temp->rightThread == 0 && temp->right != NULL)  //real child hai
            enqueue(temp->right);
    }
}
void updateStudent(unsigned int rollno, char name[])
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
void deleteNode(unsigned int rollno)
{
    struct StudentInfo *parent = NULL;
    struct StudentInfo *node = root;          //start searching from root
    struct StudentInfo *successor;          //inorder successor
    struct StudentInfo *successorParent;        //uska parent
    struct StudentInfo *child;                 //stores the child that may replace the node being deleted
    while (node != NULL && node->rollno != rollno)
    {
        parent = node;
        if (rollno < node->rollno) 
            node = node->left;
        else
        {
            if (node->rightThread == 1)    // stop searching if the right pointer is only a thread
                node = NULL;
            else
                node = node->right;
        }
    }
    if (node == NULL)
    {
        printf("Roll number not found\n");
        return;
    }
    if (node->left != NULL && node->rightThread == 0 && node->right != NULL)        // means node has both child
    {
        successorParent = node;         //initially stores the node we want to delete as the successor's parent
        successor = node->right;        //start searching from its left child
        while (successor->left != NULL)         //keeps moving left to find the inorder successor
        {
            successorParent = successor;        //s becomes sp
            successor = successor->left;        //its child becomes s
        }
        node->rollno = successor->rollno;       //copies the successor's roll number and name into the node we wanted to delete
        strcpy(node->name, successor->name);
        parent = successorParent;                 //parent now stores the successor's parent
        node = successor;                            //node now points to the successor, which will actually be removed from the tree
                                    
    }
    child = NULL;        //assume node has no child
    if (node->left != NULL) //checking left
        child = node->left;
    else if (node->rightThread == 0 && node->right != NULL) //means real child go right
        child = node->right;
    if (child != NULL)
    {
        if (parent == NULL)       //checks whether the node being deleted is the root
            root = child;           //makes the child new root
        else if (parent->left == node) //present in left
            parent->left = child;
        else                            // in right
        {
            parent->right = child;
            parent->rightThread = 0;
        }
        if (node->rightThread == 1)    //checking if the deleted one is thread or not
        {
            struct StudentInfo *temp = child;
            while(temp->rightThread == 0 && temp->right != NULL) //moves right through real right children
                temp = temp->right;
            temp->right = node->right;      //connects the rightmost node to the deleted node's inorder successor
            temp->rightThread = 1;            //marks that connection as a thread
        }
        free(node);
    }
    else
    {
        if (parent == NULL)
            root = NULL;
        else if (parent->left == node)
            parent->left = NULL;
        else
        {
            parent->right = node->right;
            parent->rightThread = 1;
        }
        free(node);
    }
    printf("Student deleted successfully\n");
}
int main()
{
    int n;
    int i;
    int choice;
    int attempts;
    int valid;
    int inputRollno;
    char name[50];
    valid = 0;
    for (attempts = 1; attempts <= 3 && valid == 0; attempts++)
    {
        printf("Enter number of students: ");
        if (scanf("%d", &n) == 1)
        {
            if (getchar() == '\n')
            {
                if (n > 0 && n <= 100)
                    valid = 1;
                else
                    printf("Invalid input! Attempt %d of 3\n", attempts);
            }
            else
            {
                clearInput();
                printf("Invalid input! Attempt %d of 3\n", attempts);
            }
        }
        else
        {
            clearInput();
            printf("Invalid input! Attempt %d of 3\n", attempts);
        }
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
        {
            printf("Enter roll number: ");
            if (scanf("%d", &inputRollno) == 1)
            {
                if (getchar() == '\n')
                {
                    if (inputRollno > 0 && searchNode((unsigned int)inputRollno) == NULL)
                    {
                        valid = 1;
                    }
                    else if (inputRollno <= 0)
                    {
                        printf("Invalid roll number! Attempt %d of 3\n", attempts);
                    }
                    else
                    {
                        printf("Roll number already exists! Attempt %d of 3\n", attempts);
                    }
                }
                else
                {
                    clearInput();
                    printf("Invalid roll number! Attempt %d of 3\n", attempts);
                }
            }
            else
            {
                clearInput();
                printf("Invalid roll number! Attempt %d of 3\n", attempts);
            }
        }
        if (valid == 0)
        {
            printf("3 attempts completed. Please enter Student %d again.\n", i + 1);
            continue;
        }
        valid = 0;
        for (attempts = 1; attempts <= 3 && valid == 0; attempts++)
        {
            printf("Enter name: ");
            if (readName(name))
                valid = 1;
            else
                printf("Invalid name! Attempt %d of 3\n", attempts);
        }
        if (valid == 0)
        {
            printf("3 attempts completed. Please enter Student %d again.\n", i + 1);
            continue;
        }
        addNode((unsigned int)inputRollno, name);
        printf("Student created successfully\n");
        i++;
    }
    while (1)
    {
        printf("\n1. Create\n");
        printf("2. Inorder\n");
        printf("3. Preorder\n");
        printf("4. Postorder\n");
        printf("5. DFS\n");
        printf("6. BFS\n");
        printf("7. Update\n");
        printf("8. Delete\n");
        printf("9. Exit\n");
        valid = 0;
        for (attempts = 1; attempts <= 3 && valid == 0; attempts++)
        {
            printf("Enter your choice: ");
            if (scanf("%d", &choice) == 1)
            {
                if (getchar() == '\n')
                {
                    if (choice >= 1 && choice <= 9)
                        valid = 1;
                    else
                        printf("Invalid input! Attempt %d of 3\n", attempts);
                }
                else
                {
                    clearInput();
                    printf("Invalid input! Attempt %d of 3\n", attempts);
                }
            }
            else
            {
                clearInput();
                printf("Invalid input! Attempt %d of 3\n", attempts);
            }
        }
        if (valid == 0)
        {
            printf("3 attempts completed. Program ended.\n");
            break;
        }
        if (choice == 1)
        {
            valid = 0;
            for (attempts = 1; attempts <= 3 && valid == 0; attempts++)
            {
                printf("Enter roll number: ");
                if (scanf("%d", &inputRollno) == 1)
                {
                    if (getchar() == '\n')
                    {
                        if (inputRollno > 0 && searchNode((unsigned int)inputRollno) == NULL)
                            valid = 1;
                        else if (inputRollno <= 0)
                            printf("Invalid roll number! Attempt %d of 3\n", attempts);
                        else
                            printf("Roll number already exists! Attempt %d of 3\n", attempts);
                    }
                    else
                    {
                        clearInput();
                        printf("Invalid roll number! Attempt %d of 3\n", attempts);
                    }
                }
                else
                {
                    clearInput();
                    printf("Invalid roll number! Attempt %d of 3\n", attempts);
                }
            }
            if (valid == 0)
                printf("3 attempts completed. Create cancelled.\n");
            else
            {
                valid = 0;
                for (attempts = 1; attempts <= 3 && valid == 0; attempts++)
                {
                    printf("Enter name: ");
                    if (readName(name))
                        valid = 1;
                    else
                        printf("Invalid name! Attempt %d of 3\n", attempts);
                }
                if (valid == 0)
                    printf("3 attempts completed. Create cancelled.\n");
                else
                {
                    addNode((unsigned int)inputRollno, name);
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
                printf("\nDepth First Traversal:\n");
                dfs(root);
            }
        }
        else if (choice == 6)
        {
            if (root == NULL)
                printf("Tree is empty\n");
            else
            {
                printf("\nBreadth First Traversal:\n");
                bfs();
            }
        }
        else if (choice == 7)
        {
            if (root == NULL)
                printf("Tree is empty\n");
            else
            {
                valid = 0;
                for (attempts = 1; attempts <= 3 && valid == 0; attempts++)
                {
                    printf("Enter roll number to update: ");
                    if (scanf("%d", &inputRollno) == 1)
                    {
                        if (getchar() == '\n')
                        {
                            if (inputRollno > 0)
                                valid = 1;
                            else
                                printf("Invalid roll number! Attempt %d of 3\n", attempts);
                        }
                        else
                        {
                            clearInput();
                            printf("Invalid roll number! Attempt %d of 3\n", attempts);
                        }
                    }
                    else
                    {
                        clearInput();
                        printf("Invalid roll number! Attempt %d of 3\n", attempts);
                    }
                }
                if (valid == 0)
                    printf("3 attempts completed. Update cancelled.\n");
                else if (searchNode((unsigned int)inputRollno) == NULL)
                    printf("Roll number not found\n");
                else
                {
                    valid = 0;
                    for (attempts = 1; attempts <= 3 && valid == 0; attempts++)
                    {
                        printf("Enter new name: ");
                        if (readName(name))
                            valid = 1;
                        else
                            printf("Invalid name! Attempt %d of 3\n", attempts);
                    }
                    if (valid == 0)
                        printf("3 attempts completed. Update cancelled.\n");
                    else
                        updateStudent((unsigned int)inputRollno, name);
                }
            }
        }
        else if (choice == 8)
        {
            if (root == NULL)
                printf("Tree is empty\n");
            else
            {
                valid = 0;
                for (attempts = 1; attempts <= 3 && valid == 0; attempts++)
                {
                    printf("Enter roll number to delete: ");
                    if (scanf("%d", &inputRollno) == 1)
                    {
                        if (getchar() == '\n')
                        {
                            if (inputRollno > 0)
                                valid = 1;
                            else
                                printf("Invalid roll number! Attempt %d of 3\n", attempts);
                        }
                        else
                        {
                            clearInput();
                            printf("Invalid roll number! Attempt %d of 3\n", attempts);
                        }
                    }
                    else
                    {
                        clearInput();
                        printf("Invalid roll number! Attempt %d of 3\n", attempts);
                    }
                }
                if (valid == 0)
                    printf("3 attempts completed. Delete cancelled.\n");
                else
                    deleteNode((unsigned int)inputRollno);
            }
        }
        else if (choice == 9)
        {
            printf("Program ended.\n");
            break;
        }
    }
    return 0;
}