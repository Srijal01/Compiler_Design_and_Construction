//Write a program to perform dead code elimination.
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#define MAX 50
typedef struct {
    char lhs;
    char rhs[20];
} Statement;
int main() 
{
    Statement stmts[MAX];
    int n;
    int live[256] = {0};
    printf("Enter number of statements: ");
    scanf("%d", &n);
    getchar();
    printf("Enter statements (e.g. a=b+c or b=a):\n");
    for (int i = 0; i < n; i++) 
    {
        scanf("%s", stmts[i].rhs);
        stmts[i].lhs = stmts[i].rhs[0];
    }
    live[stmts[n-1].lhs] = 1;
    for (int i = n - 1; i >= 0; i--) 
    {
        char lhs = stmts[i].lhs;
        if (live[lhs]) 
        {
            for (int j = 2; stmts[i].rhs[j] != '\0'; j++) 
            {
                char c = stmts[i].rhs[j];
                if (isalpha((unsigned char)c))
                    live[c] = 1;
            }
        }
    }
    printf("\nOptimized Code (after Dead Code Elimination):\n");
    printf("----------------------------------------------\n");
    for (int i = 0; i < n; i++) 
    {
        if (live[stmts[i].lhs])
            printf("%s\n", stmts[i].rhs);
    }
    printf("----------------------------------------------\n");
    return 0;
}