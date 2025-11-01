//Implement a program to convert postfix expression into assembly code.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define MAX 100
typedef struct {
    char items[MAX][10];
    int top;
} Stack;
void push(Stack *s, char *item) 
{
    if (s->top < MAX - 1) 
    {
        s->top++;
        strcpy(s->items[s->top], item);
    }
}
char* pop(Stack *s) 
{
    if (s->top >= 0) 
    {
        return s->items[s->top--];
    }
    return NULL;
}
int main() 
{
    char postfix[MAX];
    char temp[10];
    int tempCount = 1;
    Stack stack;
    stack.top = -1;
    printf("Enter a postfix expression: ");
    fgets(postfix, MAX, stdin);
    postfix[strcspn(postfix, "\n")] = 0;
    printf("\nGenerated Assembly Code:\n");
    for (int i = 0; postfix[i] != '\0'; i++) 
    {
        char ch = postfix[i];
        if (isspace(ch)) continue;
        if (isalnum(ch)) 
        {
            temp[0] = ch;
            temp[1] = '\0';
            push(&stack, temp);
        } 
        else 
        {
            char *op2 = pop(&stack);
            char *op1 = pop(&stack);
            char res[10];
            sprintf(res, "T%d", tempCount++);
            printf("MOV %s, %s\n", res, op1);
            switch (ch) 
            {
                case '+': printf("ADD %s, %s\n", res, op2); break;
                case '-': printf("SUB %s, %s\n", res, op2); break;
                case '*': printf("MUL %s, %s\n", res, op2); break;
                case '/': printf("DIV %s, %s\n", res, op2); break;
            }
            push(&stack, res);
        }
    }
    char *finalResult = pop(&stack);
    printf("\nResult stored in %s\n", finalResult);
    return 0;
}