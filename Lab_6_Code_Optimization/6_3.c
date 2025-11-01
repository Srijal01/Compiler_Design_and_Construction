//Write a program to perform common subexpression elimination.
#include <stdio.h>
#include <string.h>
#define MAX 100
typedef struct {
    char op[10];
    char arg1[10];
    char arg2[10];
    char res[10];
} Instruction;
int isEqual(Instruction a, Instruction b) 
{
    return (strcmp(a.op, b.op) == 0 && strcmp(a.arg1, b.arg1) == 0 && strcmp(a.arg2, b.arg2) == 0);
}
int main() 
{
    int n, i, j;
    Instruction code[MAX];
    printf("Enter number of instructions: ");
    scanf("%d", &n);
    getchar();
    printf("Enter instructions in format: res = arg1 op arg2\n");
    for (i = 0; i < n; i++) 
    {
        char temp[50];
        fgets(temp, sizeof(temp), stdin);
        sscanf(temp, "%s = %s %s %s", code[i].res, code[i].arg1, code[i].op, code[i].arg2);
    }
    for (i = 0; i < n; i++) 
    {
        for (j = 0; j < i; j++) 
        {
            if (isEqual(code[i], code[j])) 
            {
                strcpy(code[i].res, code[j].res);
                strcpy(code[i].op, "");
                strcpy(code[i].arg1, "");
                strcpy(code[i].arg2, "");
                break;
            }
        }
    }
    printf("\nOptimized Code:\n");
    for (i = 0; i < n; i++) 
    {
        if (strlen(code[i].op) > 0) 
        {
            printf("%s = %s %s %s\n", code[i].res, code[i].arg1, code[i].op, code[i].arg2);
        } 
        else 
        {
            printf("%s = %s (CSE applied)\n", code[i].res, code[i].res);
        }
    }
    return 0;
}