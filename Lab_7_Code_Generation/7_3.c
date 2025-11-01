//Implement a program for simple stack-based code generation for arithmetic expressions.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define MAX 100
typedef struct {
    char items[MAX];
    int top;
} CharStack;
typedef struct {
    char items[MAX][10];
    int top;
} OperandStack;
void pushChar(CharStack *s, char c) { s->items[++(s->top)] = c; }
char popChar(CharStack *s) { return s->items[(s->top)--]; }
char peekChar(CharStack *s) { return s->items[s->top]; }
int isEmptyChar(CharStack *s) { return s->top == -1; }
void pushOperand(OperandStack *s, char *item) { strcpy(s->items[++(s->top)], item); }
char* popOperand(OperandStack *s) { return s->items[(s->top)--]; }
int precedence(char op) 
{
    if(op == '+' || op == '-') return 1;
    if(op == '*' || op == '/') return 2;
    return 0;
}
void infixToPostfix(char* infix, char* postfix) 
{
    CharStack s;
    s.top = -1;
    int k = 0;
    for(int i = 0; infix[i] != '\0'; i++) 
    {
        char c = infix[i];
        if(isspace(c)) continue;
        if(isalnum(c)) 
        {
            postfix[k++] = c;
        } 
        else if(c == '(') 
        {
            pushChar(&s, c);
        } 
        else if(c == ')') 
        {
            while(!isEmptyChar(&s) && peekChar(&s) != '(')
                postfix[k++] = popChar(&s);
            popChar(&s);
        } 
        else 
        {
            while(!isEmptyChar(&s) && precedence(peekChar(&s)) >= precedence(c))
                postfix[k++] = popChar(&s);
            pushChar(&s, c);
        }
    }
    while(!isEmptyChar(&s))
        postfix[k++] = popChar(&s);
    postfix[k] = '\0';
}
void generateCode(char* postfix) 
{
    OperandStack stack;
    stack.top = -1;
    int tempCount = 1;
    printf("\nStack-Based Assembly Code:\n");
    for(int i = 0; postfix[i] != '\0'; i++) 
    {
        char c = postfix[i];
        if(isalnum(c)) 
        {
            char temp[10];
            sprintf(temp, "%c", c);
            pushOperand(&stack, temp);
        } 
        else 
        {
            char *op2 = popOperand(&stack);
            char *op1 = popOperand(&stack);
            char res[10];
            sprintf(res, "T%d", tempCount++);
            printf("PUSH %s\n", op1);
            printf("PUSH %s\n", op2);
            switch(c) 
            {
                case '+': printf("ADD\n"); break;
                case '-': printf("SUB\n"); break;
                case '*': printf("MUL\n"); break;
                case '/': printf("DIV\n"); break;
            }
            printf("POP %s\n", res);
            pushOperand(&stack, res);
        }
    }
    char* finalResult = popOperand(&stack);
    printf("\nFinal Result in %s\n", finalResult);
}
int main() 
{
    char infix[MAX], postfix[MAX];
    printf("Enter an arithmetic expression: ");
    fgets(infix, MAX, stdin);
    infix[strcspn(infix, "\n")] = 0;
    infixToPostfix(infix, postfix);
    printf("\nPostfix Expression: %s\n", postfix);
    generateCode(postfix);
    return 0;
}