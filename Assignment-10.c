#include <stdio.h>
#define MAX 10

int adjmatrix[MAX][MAX];
int vertices = 0;

int visited[MAX]; // stores whether a vertex has been visited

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

    clearInput(); // input is read successfully but "\n" from pressing "Enter" remains in the input buffer
    return n;
}

int validVertex(int v) // checks whether a vertex index exists in the "current" graph
{
    if (v < 0 || v >= vertices)
        return 0;

    return 1;
}

void createGraph()
{
    int i, j; // i for row and j for column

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
        for (j = 0; j < vertices; j++)
        {
            adjmatrix[i][j] = 0; // first initialized to zero
        }
    }

    printf("Graph created successfully!\n");
}

void displayGraph()
{
    int i, j;

    if (vertices == 0)
    {
        printf("Graph is Empty!\n");
        return;
    }

    printf("====    Graph     ===\n");
    printf("Adjacency Matrix:\n");

    for (i = 0; i < vertices; i++)
    {
        for (j = 0; j < vertices; j++)
        {
            printf("%d ", adjmatrix[i][j]);
        }
        printf("\n");
    }
}

void addEdge()
{
    int u, v;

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

    if (adjmatrix[u][v] == 1)
    {
        printf("Edge already exists!\n");
        return;
    }

    adjmatrix[u][v] = 1; // both 1 because the graph is undirected so an edge works in both directions
    adjmatrix[v][u] = 1;

    printf("Edge added successfully!\n");
}

void deleteEdge()
{
    int u, v;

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

    if (adjmatrix[u][v] == 0)
    {
        printf("Edge doesn't exist!\n");
        return;
    }

    adjmatrix[u][v] = 0; // both 0 because the graph is undirected
    adjmatrix[v][u] = 0;

    printf("Edge deleted successfully!\n");
}

void deleteVertex()
{
    int v, i, j;

    if (vertices == 0)
    {
        printf("Graph is Empty!\n");
        return;
    }

    printf("Enter the vertex to delete (0 to %d): ", vertices - 1);
    v = readInteger();

    if (!validVertex(v))
    {
        printf("Invalid vertex! Please enter the correct vertex.\n");
        return;
    }

    // shift rows upwards to remove the row of vertex v
    for (i = v; i < vertices - 1; i++) // same logic here
    {
        for (j = 0; j < vertices - 1; j++)
        {
            adjmatrix[i][j] = adjmatrix[i + 1][j];
        }
    }
    vertices--; // decrease the number of vertices after deletion
                // shift columns to the left to remove the column of vertex v
    for (i = 0; i < vertices; i++)
    {
        // if(i==v)
        // continue;

        for (j = v; j < vertices - 1; j++) //-1 coz if j will become last value then j+1 will be invalid
        {
            adjmatrix[i][j] = adjmatrix[i][j + 1];
        }
    }

    printf("Vertex deleted successfully!\n");
}

void enqueue(int vertex)
{
    if (rear < vertices - 1) // in vertex range
    {
        if (front == -1) // if empty
            front = 0;   // set to 0 as inserting first index

        rear++;               // move rear forward
        queue[rear] = vertex; // store inserted vertex in the queue
    }
}

int dequeue()
{
    int vertex;

    if (front == -1 || front > rear) // queue empty
        return -1;                   //-1 to indicate that there is no vertex available to remove

    vertex = queue[front]; // save vertex at front
    front++;               // then move front forward

    return vertex; // send removed vertex
}

void push(int vertex)
{
    if (top < vertices - 1)
    {
        top++;               // move top upward
        stack[top] = vertex; // saves the new vertex at top position
    }
}

int pop()
{
    int vertex;

    if (top == -1) // empty
        return -1; // no vertex to remove

    vertex = stack[top]; // stores topmost vertex which is to be removed
    top--;

    return vertex;
}

void BFT(int start)
{
    int row, column; // removed vertex and currently being visited vertex in row
                     // column checks every posiible neighboring vertex of row
    enqueue(start);
    visited[start] = 1; // mark the starting vertex as visited

    while (front != -1 && front <= rear)
    {
        row = dequeue();
        printf("%d ", row);

        for (column = 0; column < vertices; column++)
        {

            if (adjmatrix[row][column] == 1 && visited[column] == 0) // check for adjacent vertices that have not been visited
            {
                enqueue(column);
                visited[column] = 1; // mark the vertex as visited
            }
        }
    }
}

void DFT(int start)
{
    int row, column;

    push(start);
    visited[start] = 1; // mark the starting vertex as visited

    while (top != -1)
    {
        row = pop();
        printf("%d ", row);

        for (column = 0; column < vertices; column++)
        {

            if (adjmatrix[row][column] == 1 && visited[column] == 0) // check for adjacent vertices that have not been visited
            {
                push(column);
                visited[column] = 1; // mark the vertex as visited
            }
        }
    }
}

int main()
{
    int choice, start, i;

    createGraph();

    if (vertices == 0)
        return 0;

    do
    {
        printf("\n===== Graph Menu =====\n");
        printf("1. Display Graph\n");
        printf("2. Add Edge\n");
        printf("3. Delete Edge\n");
        printf("4. Delete Vertex\n");
        printf("5. BFT\n");
        printf("6. DFT\n");
        printf("7. Exit\n");

        printf("Enter your choice: ");
        choice = readInteger();

        switch (choice)
        {
        case 1:
            displayGraph();
            break;

        case 2:
            addEdge();
            break;

        case 3:
            deleteEdge();
            break;

        case 4:
            deleteVertex();
            break;

        case 5:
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

            for (i = 0; i < vertices; i++) // set 0 before starting
                visited[i] = 0;

            front = -1; // reset the queue before BFT
            rear = -1;

            printf("BFT: ");
            BFT(start);
            printf("\n");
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
                visited[i] = 0;

            top = -1; // reset the stack before DFT

            printf("DFT: ");
            DFT(start);
            printf("\n");
            break;

        case 7:
            printf("Program ended.\n");
            break;

        default:
            printf("Invalid choice! Please try again.\n");
        }

    } while (choice != 7);

    return 0;
}