//Write a program to construct a syntax tree for an arithmetic expression.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
typedef struct node {
    char data;
    struct node *left, *right;
} Node;
Node* stack[100];
int top = -1;
void push(Node* n) 
{
    stack[++top] = n;
}
Node* pop() 
{
    return stack[top--];
}
Node* newNode(char data) 
{
    Node* n = (Node*)malloc(sizeof(Node));
    n->data = data;
    n->left = n->right = NULL;
    return n;
}
int isOperator(char c) 
{
    return (c == '+' || c == '-' || c == '*' || c == '/' || c == '^');
}
Node* constructTree(char postfix[]) 
{
    Node *t1, *t2, *t;
    for (int i = 0; postfix[i] != '\0'; i++) 
    {
        if (isspace(postfix[i]))
            continue;
        if (isalnum(postfix[i])) 
        {
            t = newNode(postfix[i]);
            push(t);
        }
        else if (isOperator(postfix[i])) 
        {
            t = newNode(postfix[i]);
            t1 = pop();
            t2 = pop();
            t->right = t1;
            t->left = t2;
            push(t);
        }
    }
    t = pop();
    return t;
}
void inorder(Node* t) 
{
    if (t != NULL) 
    {
        if (isOperator(t->data))
            printf("(");
        inorder(t->left);
        printf("%c", t->data);
        inorder(t->right);
        if (isOperator(t->data))
            printf(")");
    }
}
void preorder(Node* t) 
{
    if (t != NULL) 
    {
        printf("%c", t->data);
        preorder(t->left);
        preorder(t->right);
    }
}
void postorder(Node* t) 
{
    if (t != NULL) 
    {
        postorder(t->left);
        postorder(t->right);
        printf("%c", t->data);
    }
}
int main() 
{
    char postfix[100];
    Node* root;
    printf("Enter postfix expression (e.g. ab+c*): ");
    scanf("%s", postfix);
    root = constructTree(postfix);
    printf("\nInorder (Infix expression): ");
    inorder(root);
    printf("\nPreorder (Prefix expression): ");
    preorder(root);
    printf("\nPostorder (Postfix expression): ");
    postorder(root);
    printf("\n");
    return 0;
}