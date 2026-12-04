
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

struct Node
{
    int vertex;
    struct Node *next;
};

struct Node *graph[MAX] = {NULL};       //an array of pointers where each position represents a vertex and stores the address of its linked list
int vertices = 0;                        //null coz  initially all linked list are empty

int visited[MAX];                

int queue[MAX];
int front = -1, rear = -1;

int stack[MAX];
int top = -1;

void clearInput()
{
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF)
        ;
}

int readInteger()
{
    int n;

    while (scanf("%d", &n) != 1)
    {
        printf("Invalid input! Enter an integer: ");
        clearInput();
    }

    clearInput();         // input is read successfully but "\n" from pressing Enter remains in the input buffer
    return n;
}

int validVertex(int v)            // checks whether a vertex index exists in the current graph
{
    if (v < 0 || v >= vertices)
        return 0;

    return 1;
}

void createGraph()
{
    int i;
    struct Node *temp;

    // free the previous graph before creating a new one
    for (i = 0; i < MAX; i++)
    {
        while (graph[i] != NULL)     // until ll there becomes empty
        {
            temp = graph[i];                 // 1st node in temp
            graph[i] = graph[i]->next;    // move graph pointer to next node
            free(temp);                     // free temp 
        }
    }

    printf("Enter number of vertices (max %d): ", MAX);
    vertices = readInteger();

    if (vertices < 1 || vertices > MAX)
    {
        printf("Invalid number of vertices!\n");
        vertices = 0; // prevents the function from continuing with an invalid graph
        return;
    }

    for (i = 0; i < vertices; i++)
    {
        graph[i] = NULL;               //initializing each vertex's ll  to null
    }

    printf("Graph created successfully!\n");
}


void displayGraph()
{
    int i;
    struct Node *temp;

    if (vertices == 0)
    {
        printf("Graph is Empty!\n");
        return;
    }

    printf("\nGraph Representation:\n");

    for (i = 0; i < vertices; i++)
    {
        printf("(%d) -> ", i);

        temp = graph[i];

        while (temp != NULL)        //traverse till last node in that ll
        {
            printf("%d -> ", temp->vertex);      // print vertex
            temp = temp->next;                // move to next
        }

        printf("NULL\n");
    }
}

void addEdge()
{
    int u, v;
    struct Node *newNode1 , *newNode2, *temp; //nn1 for storing v in ll of u
                                              // nn2 for storing u in ll of v
    if (vertices == 0)
    {
        printf("Graph is Empty!\n");
        return;
    }

    printf("Enter 1st vertex (0 to %d): ", vertices - 1);
    u = readInteger();

    if (!validVertex(u))
    {
        printf("1st vertex is invalid!\n");
        return;
    }

    printf("Enter 2nd vertex (0 to %d): ", vertices - 1);
    v = readInteger();

    if (!validVertex(v))
    {
        printf("2nd vertex is invalid!\n");
        return;
    }

    if (u == v)
    {
        printf("Can't create an edge between the same vertex!\n");
        return;
    }

    // check whether the edge already exists
    temp = graph[u];

    while (temp != NULL)
    {
        if (temp->vertex == v)
        {
            printf("Edge already exists!\n");
            return;
        }

        temp = temp->next;
    }

    // create node for vertex v in u's ll
    newNode1 = (struct Node *)malloc(sizeof(struct Node));

    if (newNode1 == NULL)
    {
        printf("Memory allocation failed!\n");
        return;
    }

    newNode1->vertex = v;      //storing vertex
    newNode1->next = graph[u];  //connects new node to 1st node of graph

    // create node for vertex u in v's ll
    newNode2 = (struct Node *)malloc(sizeof(struct Node));

    if (newNode2 == NULL)
    {
        free(newNode1);
        printf("Memory allocation failed!\n");
        return;
    }

    newNode2->vertex = u;            //same
    newNode2->next = graph[v];

    // update both linked lists because graph is undirected
    graph[u] = newNode1;
    graph[v] = newNode2;

    printf("Edge added successfully!\n");
}

void deleteEdge()
{
    int u, v;
    struct Node *temp, *prev;

    if (vertices == 0)
    {
        printf("Graph is Empty!\n");
        return;
    }

    printf("Enter 1st vertex (0 to %d): ", vertices - 1);
    u = readInteger();

    if (!validVertex(u))
    {
        printf("1st vertex is invalid!\n");
        return;
    }

    printf("Enter 2nd vertex (0 to %d): ", vertices - 1);
    v = readInteger();

    if (!validVertex(v))
    {
        printf("2nd vertex is invalid!\n");
        return;
    }

    if (u == v)
    {
        printf("Edge between the same vertex doesn't exist!\n");
        return;
    }

    // search and delete v from the linked list of u
    prev = NULL;
    temp = graph[u];

    while (temp != NULL && temp->vertex != v)   //temp!= null is to check that current node exits or not
    {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL)
    {
        printf("Edge doesn't exist!\n");
        return;
    }
    //if after this prev is still null means vertex is found in 1st node
    if (prev == NULL)
        graph[u] = temp->next;  // make next node to the temp as 1st node in ll
    else
        prev->next = temp->next;  //else connect prev to directly next node of temp 

    free(temp); //free temp

    // search and delete u from the linked list of v
    prev = NULL;
    temp = graph[v];

    while (temp != NULL && temp->vertex != u)
    {
        prev = temp;
        temp = temp->next;
    }

    if (temp != NULL)
    {
        if (prev == NULL)
            graph[v] = temp->next;
        else
            prev->next = temp->next;

        free(temp);
    }

    printf("Edge deleted successfully!\n");
}

void deleteVertex()
{
    int v, i;
    struct Node *temp, *prev;

    if (vertices == 0)
    {
        printf("Graph is Empty!\n");
        return;
    }

    printf("Enter vertex to delete (0 to %d): ", vertices - 1);
    v = readInteger();

    if (!validVertex(v))
    {
        printf("Invalid vertex!\n");
        return;
    }

    // remove all connections pointing towards vertex v
    for (i = 0; i < vertices; i++)
    {
        if (i != v)    // will skip the vertex v 
        {                                   //ex of 0,1,2 and v=2
            prev = NULL;
            temp = graph[i];            //i=0

            while (temp != NULL)       
            {
                if (temp->vertex == v)     //same logic
                {
                    if (prev == NULL)          // means found in 1st node
                        graph[i] = temp->next;    //make the next node to temp as 1st node
                    else
                        prev->next = temp->next; // connect prev to next of temp

                    free(temp); // and free temp here vertex deleted from other vertex's ll
                    break;
                }

                prev = temp;             // continue finding
                temp = temp->next;
            }
        }
    }

    // delete the linked list of vertex v
    temp = graph[v];   //1st node

    while (temp != NULL) //till all nodes are removed
    {
        graph[v] = temp->next; //make next node 1st node
        free(temp);      //delete 1st node
        temp = graph[v];   //again same to delete all nodes in that ll
    }

    // shift the remaining vertex lists to the left
    for (i = v; i < vertices - 1; i++)  //starting from v
    {
        graph[i] = graph[i + 1];
    }

    graph[vertices - 1] = NULL;  //last vertex set to null

    // decrease vertex numbers greater than v
    for (i = 0; i < vertices - 1; i++)
    {
        temp = graph[i];

        while (temp != NULL)
        {
            if (temp->vertex > v)  // if grater than v 
                temp->vertex--;  // reduce by one

            temp = temp->next;     //  move next
        }
    }

    vertices--;  // final decrease total number of vertices

    printf("Vertex deleted successfully!\n");
}

// insert vertex into the queue
void enqueue(int vertex)
{
    if (rear < vertices - 1)//in vertex range
    {
        if (front == -1)//if empty
            front = 0;//set to 0 as inserting first index

        rear++; // move rear forward
        queue[rear] = vertex;//store inserted vertex in the queue
    }
}

// remove vertex from the queue
int dequeue()
{
    int vertex;

    if (front == -1 || front > rear) //queue empty 
        return -1;                    //-1 to indicate that there is no vertex available to remove

    vertex = queue[front];            //save vertex at front
    front++;                          //then move front forward

    return vertex;                      //send removed vertex
}

// insert vertex into the stack
void push(int vertex)
{
    if (top < vertices - 1)
    {
        top++;     // move top upward
        stack[top] = vertex;   //saves the new vertex at top position
    }
}

// remove vertex from the stack
int pop()
{
    int vertex;

    if (top == -1)   //empty
        return -1;    // no vertex to remove   

    vertex = stack[top];    // stores topmost vertex which is to be removed  
    top--;

    return vertex;
}

void BFT(int start)
{
    int row, column;
    struct Node *temp;

    enqueue(start);
    visited[start] = 1;   // mark the starting vertex as visited

    while (front != -1 && front <= rear)
    {
        row = dequeue();  // get the vertex in row
        printf("%d ", row); //print vertex

        // traverse the linked list of the current vertex
        temp = graph[row];  //traversing the adjacency list of the current vertex
                               //0
        while (temp != NULL)   //continue till last
        {
            column = temp->vertex;    //2  that is connected vertex

            if (visited[column] == 0) // check if  2 is visited
            {
                enqueue(column);  // enqueue 2
                visited[column] = 1; // 2 visited
            }

            temp = temp->next;   // move to next
        }
    }
}

void DFT(int start)           
{
    int row, column;
    struct Node *temp;

    push(start);
    visited[start] = 1;

    while (top != -1)
    {
        row = pop();
        printf("%d ", row);

        // traverse the linked list of the current vertex
        temp = graph[row];

        while (temp != NULL)
        {
            column = temp->vertex;

            if (visited[column] == 0)
            {
                push(column);
                visited[column] = 1;
            }

            temp = temp->next;
        }
    }
}

int main()
{
    int choice, start, i;

    do
    {
        printf("\n===== Graph Menu =====\n");
        printf("1. Create Graph\n");
        printf("2. Display Graph\n");
        printf("3. Add Edge\n");
        printf("4. Delete Edge\n");
        printf("5. Delete Vertex\n");
        printf("6. BFT\n");
        printf("7. DFT\n");
        printf("8. Exit\n");

        printf("Enter your choice: ");
        choice = readInteger();

        switch (choice)
        {
        case 1:
            createGraph();
            break;

        case 2:
            displayGraph();
            break;

        case 3:
            addEdge();
            break;

        case 4:
            deleteEdge();
            break;

        case 5:
            deleteVertex();
            break;

        case 6:
            if (vertices == 0)
            {
                printf("Graph is Empty!\n");
                break;
            }

            printf("Enter starting vertex (0 to %d): ", vertices - 1);
            start = readInteger();

            if (!validVertex(start))
            {
                printf("Invalid vertex!\n");
                break;
            }

            for (i = 0; i < vertices; i++)
                visited[i] = 0;  // setting zero before traversal

            front = -1;
            rear = -1;

            printf("BFT: ");
            BFT(start);
            printf("\n");
            break;

        case 7:
            if (vertices == 0)
            {
                printf("Graph is Empty!\n");
                break;
            }

            printf("Enter starting vertex (0 to %d): ", vertices - 1);
            start = readInteger();

            if (!validVertex(start))
            {
                printf("Invalid vertex!\n");
                break;
            }

            for (i = 0; i < vertices; i++)
                visited[i] = 0;

            top = -1;

            printf("DFT: ");
            DFT(start);
            printf("\n");
            break;

        case 8:
            printf("Program ended.\n");
            break;

        default:
            printf("Invalid choice! Please try again.\n");
        }

    } while (choice != 8);

    return 0;
}
