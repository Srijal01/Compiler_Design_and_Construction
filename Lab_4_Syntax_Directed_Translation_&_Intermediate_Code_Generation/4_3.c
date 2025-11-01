//Implement a program to generate postfix notation from infix notation.
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#define MAX 100
char stack[MAX];
int top = -1;
void push(char c) 
{
    if (top == MAX - 1) 
    {
        printf("Stack overflow\n");
        return;
    }
    stack[++top] = c;
}
char pop() 
{
    if (top == -1)
        return -1;
    return stack[top--];
}
char peek() 
{
    if (top == -1)
        return -1;
    return stack[top];
}
int precedence(char op) 
{
    if (op == '^')
        return 3;
    if (op == '*' || op == '/')
        return 2;
    if (op == '+' || op == '-')
        return 1;
    return 0;
}
void infixToPostfix(char *exp) 
{
    char *e, x;
    char postfix[MAX];
    int k = 0;
    e = exp;
    while (*e != '\0') 
    {
        if (isalnum(*e)) 
        {
            postfix[k++] = *e;
        } 
        else if (*e == '(') 
        {
            push(*e);
        } 
        else if (*e == ')') 
        {
            while ((x = pop()) != '(')
                postfix[k++] = x;
        } 
        else 
        {
            while (precedence(peek()) >= precedence(*e))
                postfix[k++] = pop();
            push(*e);
        }
        e++;
    }
    while (top != -1)
        postfix[k++] = pop();
    postfix[k] = '\0';
    printf("\nPostfix Expression: %s\n", postfix);
}
int main() 
{
    char exp[MAX];
    printf("Enter an infix expression: ");
    scanf("%s", exp);
    infixToPostfix(exp);
    return 0;
}