// Assignment-02 : Write C program to implement queue using array
#include <stdio.h>

#define MAX 5// it creates a  "constant"

int queue[MAX];
int front = -1;
int rear = -1;

int checkinteger(int *num) // func for checking whether the user entered a proper integer for both choice and value
{                  //num is a pointer variable that stores the address of an integer variable
    char extra;//stores an extra character entered by the user to detect input such as 12abc or 12 3

    if (scanf("%d%c", num, &extra) == 2 && extra == '\n') //num ke aage & sign nahi coz  num is already a pointer, scanf() can store the integer directly at that address
        return 1;                                         //integer read kro then enter hi aana chiye

    while (getchar() != '\n');//to remove the remaining invalid characters from the input buffer until the newline character is reached

    return 0;
}

void enqueue(int value) {
    if (rear == MAX - 1) {
        printf("Queue is full\n");
    }
    else {
        if (front == -1) //if this is the first element, front changes from -1 to 0
            front = 0;

        rear++;         //moves rear to the insertion position
        queue[rear] = value; // store value in queue

        printf("%d inserted into queue\n", value);
    }
}

void dequeue() {
    if (front == -1 || front > rear) //front > rear means the front pointer has crossed the rear pointer matlab all elemnts are deleted
    
    {
        printf("Queue is empty\n");
    }
    else {
        printf("%d deleted from queue\n", queue[front]);
        front++;
    }
}

void display() {
    int i;

    if (front == -1 || front > rear)
    {
        printf("Queue is empty\n");
    }
    else {
        printf("Queue Data: ");

        for (i = front; i <= rear; i++)
            printf("%d ", queue[i]);

        printf("\n");
    }
}

int main() {
    int choice, value;
    int attempts, valid; // valid acts like a flag

    while (1) //infinite loop to continuously display the menu and allow the user to perform queue operations repeatedly until they select Exit.
    {
        valid = 0;

        for (attempts = 1; attempts <= 3; attempts++) {
            printf("\n1. Enqueue\n");
            printf("2. Dequeue\n");
            printf("3. Display\n");
            printf("4. Exit\n");
            printf("Enter your choice: ");

            if (!checkinteger(&choice))// yee input leta hai and returned value ko check karta hai
            {
                printf("Invalid choice!\n");
                continue;
            }

            if (choice < 1 || choice > 4) {
                printf("Invalid choice!\n");
                continue;
            }

            valid = 1;
            break;
        }

        if (!valid) {
            printf("3 wrong attempts. Returning to main menu.\n");
            continue;
        }

        switch (choice) {
            case 1:
                valid = 0;

                for (attempts = 1; attempts <= 3; attempts++) {
                    printf("Enter value: ");

                    if (!checkinteger(&value)) {
                        printf("Invalid input! Please enter an integer.\n");
                        continue;
                    }
                    if (value < 0) {
                        printf("Invalid input! Negative values are not allowed.\n");
                        continue;
                    }

                    valid = 1;
                    break;
                }

                if (!valid) {
                    printf("3 wrong attempts. Returning to main menu.\n");
                    break;
                }

                enqueue(value);
                break;

            case 2:
                dequeue();
                break;

            case 3:
                display();
                break;

            case 4:
                printf("Exiting program...\n");
                return 0;
        }
    }

    return 0;
}
