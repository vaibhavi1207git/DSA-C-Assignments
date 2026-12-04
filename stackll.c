// Online C compiler (editor)
// Write and run C online using this editor.

#include <stdio.h>
#include <stdlib.h>

struct stack
{
    int data;
    struct stack *next;
};

struct stack *top=NULL;

void push(int value)
{
    struct stack *temp=(struct stack*)malloc(sizeof(struct stack));
    if(temp==NULL)
      printf("\nMemory allocation failed");
    
    temp->data=value;
    temp->next=top;
    top=temp;

    printf("\nvalue pushed");    
}
void pop(){

    struct stack *temp;

    if(top==NULL)
        printf("\nstack is empty");
    temp=top;
    printf("\n%d popped",top->data);
    top=top->next;
    free(temp);
    
}
void display(){

    struct stack *temp;
    if(top==NULL){
        printf("\n stack is empty");
    }
    
    temp=top;
    while(temp!=NULL){
        printf(" %d ",temp->data);
        temp=temp->next;
        printf("\n");
        
    }
}
void update()
{
    int oldvalue, newvalue;
    struct stack *temp;
    if(top==NULL)
    {
        printf("\nStack is empty");
        return;
    }
    printf("\n enter old value: ");
    scanf("%d", &oldvalue);

    printf("\n enter new value: ");
    scanf("%d", &newvalue);
    temp=top;
    while(temp!=NULL){
        if(temp->data==oldvalue){
            temp->data=newvalue;
            return;
        }
        temp=temp->next;
    }
    printf("\nValue not found in stack");
}
int main() {
    

    int choice,value;
    
while(1)
{
    printf("\n1.Push");
    printf("\n2.Pop");
    printf("\n3.Display");
    printf("\n4.exit");
    printf("\n5.Update");
    printf("\nEnter your choice: ");
    scanf("%d",&choice);

    switch(choice)
    {

        case 1:
            printf("\nEnter the value : ");
            scanf("%d",&value);
            push(value);
            break;
        case 2:
            pop();
            break;
        case 3:
            display();
            break;
        case 4:
            printf("\nexiting program");
            return 0;
        case 5:
             update();
             break;
       default:
           printf("Invalid choice");

    }
    
}
      
    return 0;
}