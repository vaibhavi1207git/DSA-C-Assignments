#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *left;
    struct node *right;
};
struct node *root = NULL;


void insertnode()
{
    int value;
    printf("\nEnter the value:");
    scanf("%d ", &value);
    struct node *newnode = (struct node *)malloc(sizeof(struct node));
    struct node *temp;

    if (newnode == NULL)
    {
        printf("\nmemory allocation failed");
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

    while (1)
    {
        temp = root;

        if (value > temp->data)
        {
            if (temp->right == NULL)
            {
                temp->right = newnode;
                return;
            }
            else
            {
                temp = temp->right;
            }
        }

        if (value < temp->data)
        {
            if (temp->left == NULL)
            {
                temp->left = newnode;
                return;
            }
            else
            {
                temp = temp->left;
            }
        }
        else
        {
            printf("duplicate values not allowed");
            return;
        }
    }
}
void upadtenode()
{



}
void deletenode(int value){
    struct node *temp=root;
    struct node *parent=NULL;

    while(temp!=NULL&&temp->data!=value)
    {
        parent=temp;

        if(value<temp->data)
        {
            temp=temp->left;
        }
        else
        {
            temp=temp->right;
        }

    }
    if(temp==NULL){
        printf("value not found");
        return;
    }
    //now case 1 leaf node
    if(temp->left==NULL&&temp->right==NULL)
    {
        if(parent==NULL){
            root=NULL;
            return;

        }
        else if(parent->left==temp)
        {
            parent->left=NULL;

        }
        else
        {
            parent->right=NULL;
        }
        free(temp);

    }
    //case 2 delete wala has one child

    else if(temp->left==NULL||temp->right==NULL) //means single child
    {
        struct node *child;
        if(temp->left!=NULL)
        {
            child = temp->left;
        }
        else{
            child=temp->right;
        }

        //connect parent to child
        if(parent==NULL)
        {
            root=child;
            return;
        }


        else if(parent->left=temp)
        {
            parent->left=child;
        }
        else
        {
            parent->right=child;
        }
        free(temp);

        

    }
    //case 3 two child
    else //if(temp->left!=NULL&&temp->right!=NULL) 
    { 
        struct node *successor;
        struct node *successorparent;

        successorparent=temp;
        successor=temp->right;

        while(successor->left!=NULL){
            successorparent=successor;
            successor=successor->left;


        }
        temp->data=successor->data;

        if(successorparent->left==successor)
        {
            successorparent->left=successor->right;

        }
        else{
            successorparent->right=successor->right;
        }

        free(successor);



    }
    printf("\nNode deleted succesfully");



}