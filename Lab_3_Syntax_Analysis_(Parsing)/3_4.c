//Write a program to implement shift-reduce parsing.
#include <stdio.h>
#include <string.h>
#define MAX 100
char stack[MAX];
char input[MAX];
int top = -1;
// Grammar Example:
// E -> E+E | E*E | (E) | id
// This program assumes single-character tokens like: id = 'i'
void push(char c) 
{
    stack[++top] = c;
}
void pop() 
{
    if (top >= 0)
        top--;
}
void display(int i, int j) 
{
    printf("\n%-20s%-20s", stack, input + i);
    if (j == 1)
        printf("SHIFT");
    else
        printf("REDUCE");
}
void reduce() 
{
    int flag = 1;
    while (flag) 
    {
        flag = 0;
        // E->id (i)
        if (top >= 0 && stack[top] == 'i') 
        {
            stack[top] = 'E';
            flag = 1;
            display(0, 2);
        }
        // E->(E)
        else if (top >= 2 && stack[top] == ')' && stack[top - 2] == '(' && stack[top - 1] == 'E') 
        {
            top -= 2;
            stack[top] = 'E';
            flag = 1;
            display(0, 2);
        }
        // E->E+E
        else if (top >= 2 && stack[top] == 'E' && stack[top - 1] == '+' && stack[top - 2] == 'E') 
        {
            top -= 2;
            stack[top] = 'E';
            flag = 1;
            display(0, 2);
        }
        // E->E*E
        else if (top >= 2 && stack[top] == 'E' && stack[top - 1] == '*' && stack[top - 2] == 'E') 
        {
            top -= 2;
            stack[top] = 'E';
            flag = 1;
            display(0, 2);
        }
    }
}
int main() 
{
    int i = 0;
    printf("Enter the input string (e.g. i+i*i or (i+i)*i): ");
    scanf("%s", input);
    printf("\nSTACK\t\tINPUT\t\tACTION");
    while (input[i] != '\0') 
    {
        push(input[i]);
        input[i] = ' ';
        display(i + 1, 1);
        reduce();
        i++;
    }
    reduce();
    if (top == 0 && stack[top] == 'E')
        printf("\n\nString Accepted.\n");
    else
        printf("\n\nString Rejected.\n");
    return 0;
}