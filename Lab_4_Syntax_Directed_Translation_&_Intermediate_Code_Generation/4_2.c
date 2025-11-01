//Implement a program to generate quadruples and triples for an arithmetic expression.
#include <stdio.h>
#include <string.h>
#include <ctype.h>
char expr[100];
int tempCount = 1;
struct Quadruple {
    char op;
    char arg1[10];
    char arg2[10];
    char result[10];
} quad[20];
struct Triple {
    char op;
    char arg1[10];
    char arg2[10];
} trip[20];
int qIndex = 0, tIndex = 0;
void newTemp(char *t) 
{
    sprintf(t, "t%d", tempCount++);
}
void gen(char op, char *arg1, char *arg2) 
{
    char result[10];
    newTemp(result);
    quad[qIndex].op = op;
    strcpy(quad[qIndex].arg1, arg1);
    strcpy(quad[qIndex].arg2, arg2);
    strcpy(quad[qIndex].result, result);
    qIndex++;
    trip[tIndex].op = op;
    strcpy(trip[tIndex].arg1, arg1);
    strcpy(trip[tIndex].arg2, arg2);
    tIndex++;
    char tempExpr[100], replace[5];
    sprintf(replace, "%c%c%c", *arg1, op, *arg2);
    char *pos = strstr(expr, replace);
    if (pos != NULL) 
    {
        int len = strlen(replace);
        strcpy(tempExpr, pos + len);
        sprintf(pos, "%s%s", result, tempExpr);
    }
}
void parse() 
{
    int i;
    for (i = 0; expr[i] != '\0'; i++) 
    {
        if (expr[i] == '*' || expr[i] == '/') 
        {
            char arg1[2] = {expr[i - 1], '\0'};
            char arg2[2] = {expr[i + 1], '\0'};
            gen(expr[i], arg1, arg2);
            i = -1;
        }
    }
    for (i = 0; expr[i] != '\0'; i++) 
    {
        if (expr[i] == '+' || expr[i] == '-') 
        {
            char arg1[2] = {expr[i - 1], '\0'};
            char arg2[2] = {expr[i + 1], '\0'};
            gen(expr[i], arg1, arg2);
            i = -1;
        }
    }
}
int main() 
{
    printf("Enter an arithmetic expression (no parentheses): ");
    scanf("%s", expr);
    parse();
    printf("\n--- QUADRUPLES ---\n");
    printf("Op\tArg1\tArg2\tResult\n");
    for (int i = 0; i < qIndex; i++) 
    {
        printf("%c\t%s\t%s\t%s\n", quad[i].op, quad[i].arg1, quad[i].arg2, quad[i].result);
    }
    printf("\n--- TRIPLES ---\n");
    printf("No\tOp\tArg1\tArg2\n");
    for (int i = 0; i < tIndex; i++) 
    {
        printf("(%d)\t%c\t%s\t%s\n", i, trip[i].op, trip[i].arg1, trip[i].arg2);
    }
    return 0;
}