#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *left;
    struct node *right;
};
struct node *root = NULL;

struct queue
{
    struct node *data;
    struct queue *next;
};

struct queue *rear = NULL, *front = NULL;

struct stack
{
    struct node *data;
    struct stack *next;
};
struct stack *top = NULL;

int queueempty()
{
    if (front == NULL)
        return 1;
    else
        return 0;
}

void enqueue(struct node *newnode)
{
    struct queue *temp = (struct queue *)malloc(sizeof(struct queue));
    if (temp == NULL)
    {
        printf("\nmemory allocation failed");
        return;
    }
    temp->data = newnode;
    temp->next = NULL;

    if (rear == NULL)
    {
        rear = temp;
        front = temp;
    }
    else
    {
        rear->next = temp;
        rear = temp;
    }
}

struct node *dequeue()
{
    struct queue *temp;
    struct node *newnode;

    if (front == NULL)
    {
        printf("\nqueue is empty");
        return NULL;
    }
    temp = front;
    newnode = temp->data;
    front = front->next;

    if (front == NULL)
    {
        rear = NULL;
    }

    free(temp);
    return newnode;
}

void push(struct node *newnode)
{
    struct stack *temp = (struct stack *)malloc(sizeof(struct stack));
    if (temp == NULL)
    {
        printf("\n memory allocation failed");
        return;
    }
    temp->data = newnode;
    temp->next = top;
    top = temp;
}

struct node *pop()
{

    struct stack *temp;
    struct node *newnode;

    if (top == NULL)
    {
        printf("\nstack empty");
        return NULL;
    }

    temp = top;
    newnode = temp->data;
    top = top->next;
    free(temp);
    return newnode;
}

// level by level insertion(bfs)
void addnode(int value)
{
    struct node *newnode = (struct node *)malloc(sizeof(struct node));
    struct node *temp;

    if (newnode == NULL)
    {
        printf("\n memory allocation failed");
        return;
    }

    newnode->data = value;
    newnode->left = NULL;
    newnode->right = NULL;

    if (root == NULL)
    {
        root = newnode;
        return;
    }

    enqueue(root);

    while (!queueempty())
    {

        temp = dequeue();

        if (temp->left == NULL)
        {
            temp->left = newnode;
            return;
        }
        else
        {
            enqueue(temp->left);
        }
        if (temp->right == NULL)
        {
            temp->right = newnode;
            return;
        }
        else
        {
            enqueue(temp->right);
        }
    }
}

void displaylevelbylevel()
{
    struct node *temp;

    if (root == NULL)
    {
        printf("Tree is empty");
        return;
    }

    enqueue(root);

    while (!queueempty())
    {
        temp = dequeue();

        printf("\n %d ", temp->data);

        if (temp->left != NULL)
        {
            enqueue(temp->left);
        }
        if (temp->right != NULL)
        {
            enqueue(temp->right);
        }
    }
}
void inorder(struct node *newnode) // L-N-R
{
    if (newnode != NULL)
    {
        preorder(newnode->left);
        printf("%d",newnode->data);
        preorder(newnode->right);
    }
}

void preorder(struct node *newnode)
{
    if (newnode != NULL)
    {
        printf(newnode->data);

        preorder(newnode->left);
        preorder(newnode->right);
    }
}

void postorder(struct node *newnode)
{
    if (newnode != NULL)
    {

        postorder(newnode->left);
        postorder(newnode->right);
        printf(newnode->data);
    }
}

void preorderiterative()
{
    struct node *newnode;

    if (root == NULL)
    {
        printf("\nTree empty");
        return;
    }

    push(root);

    while (top != NULL)
    {

        newnode = pop();
        printf("\n %d", newnode->data);

        if (newnode->right != NULL)
        {
            push(newnode->right);
        }
        if (newnode->left != NULL)
        {
            push(newnode->left);
        }
    }
}

void inorderiterartive()
{
}
void postorderiterative()
{
}
void deletenode(int value)
{
    struct node *temp;
    struct node *keynode = NULL;
    struct node *deepest = NULL;
    struct node *parent = NULL;
    if (root == NULL)
    {
        printf("\nempty");
        return;
    }
    enqueue(root);
    while (!queueempty())
    {

        temp = dequeue();
        if (temp->data == value && keynode == NULL)
        {
            keynode = temp;
        }
        deepest = temp;

        if (temp->left != NULL)
        {
            enqueue(temp->left);
        }
        if (temp->right != NULL)
        {
            enqueue(temp->right);
        }
    }
    if (keynode == NULL)
    {
        printf("\nvalue not found");
        return;
    }
    if (deepest == root)
    {
        root = NULL;
        free(deepest);
        return;
    }
    // again bfs to find parent of deepest
    enqueue(root);
    while (!queueempty())
    {
        temp = dequeue();
        if (temp->left == deepest || temp->right == deepest)
        {
            parent = temp;
            break;
        }
        if (temp->left != NULL)
        {
            enqueue(temp->left);
        }
        if (temp->right != NULL)
        {
            enqueue(temp->right);
        }
    }
    // copy the contents and remove the pointer
    keynode->data = deepest->data;

    if (parent->left == deepest)
        parent->left = NULL;

    else
        parent->right = NULL;

    free(deepest);

    printf("\nDeleted node");
}

void updatenode()
{
    int oldvalue, newvalue;
    struct node *temp;

    if (root == NULL)
    {
        printf("\ntree empty");
    }

    enqueue(root);

    while (!queueempty())
    {

        temp = dequeue();

        if (temp->data == oldvalue)
        {

            temp->data = newvalue;
            printf("\nvalue updated successfully");
            return;
        }

        if (temp->left != NULL)
        {
            enqueue(temp->left);
        }

        if (temp->left != NULL)
        {
            enqueue(temp->left);
        }
    }

    printf("\nValue not found!");
}

int main()
{
    int choice, value;
    while (1)
    {
        printf("\n1.Insert node");
        printf("\n2.display(level order)");
        printf("\n3.Recursive Display");
        printf("\n4.update");
        printf("\n5.delete");

        switch (choice)
        {
        case 1:
            printf("Enter value:");
            scanf("%d", value);
            addnode(value);
        }
    }

    return 0;
}