//Implement semantic checks for undeclared variables.
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#define MAX 50
char declared[MAX][10];
int n = 0;
int isDeclared(char var) 
{
    for (int i = 0; i < n; i++) 
    {
        if (declared[i][0] == var)
            return 1;
    }
    return 0;
}
int main() 
{
    char expr[100];
    int i, undeclaredFlag = 0;
    printf("Enter number of declared variables: ");
    scanf("%d", &n);
    printf("Enter variable names:\n");
    for (i = 0; i < n; i++) 
    {
        scanf("%s", declared[i]);
    }
    printf("\nEnter an expression: ");
    scanf("%s", expr);
    printf("\nChecking for undeclared variables...\n");
    for (i = 0; expr[i] != '\0'; i++) 
    {
        if (isalpha(expr[i])) 
        {
            if (!isDeclared(expr[i])) 
            {
                printf("Error: Variable '%c' is undeclared!\n", expr[i]);
                undeclaredFlag = 1;
            }
        }
    }
    if (!undeclaredFlag)
        printf("All variables are declared.\n");
    return 0;
}