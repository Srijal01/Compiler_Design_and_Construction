//Write a program to check type compatibility of variables in an expression.
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#define MAX 20
struct Symbol {
    char name[10];
    char type[10];
} table[MAX];
int count = 0;
void insert(char name[], char type[]) 
{
    strcpy(table[count].name, name);
    strcpy(table[count].type, type);
    count++;
}
char* getType(char var) 
{
    static char type[10];
    for (int i = 0; i < count; i++) 
    {
        if (table[i].name[0] == var) 
        {
            strcpy(type, table[i].type);
            return type;
        }
    }
    return "undef";
}
char* checkType(char *t1, char *t2) 
{
    if (strcmp(t1, "undef") == 0 || strcmp(t2, "undef") == 0)
        return "undefined";
    if (strcmp(t1, t2) == 0)
        return t1;
    if ((strcmp(t1, "int") == 0 && strcmp(t2, "float") == 0) || (strcmp(t1, "float") == 0 && strcmp(t2, "int") == 0))
        return "float";
    return "incompatible";
}
int main() 
{
    int n;
    char expr[50];
    printf("Enter number of variables: ");
    scanf("%d", &n);
    for (int i = 0; i < n; i++) 
    {
        char name[10], type[10];
        printf("Enter variable name: ");
        scanf("%s", name);
        printf("Enter type (int/float/char): ");
        scanf("%s", type);
        insert(name, type);
    }
    printf("\nEnter expression (e.g. a+b*c): ");
    scanf("%s", expr);
    char currentType[10] = "undef";
    int i;
    for (i = 0; expr[i] != '\0'; i++) 
    {
        if (isalpha(expr[i])) 
        {
            char *varType = getType(expr[i]);
            if (strcmp(currentType, "undef") == 0)
                strcpy(currentType, varType);
            else
                strcpy(currentType, checkType(currentType, varType));
        }
    }
    printf("\nFinal evaluated type: %s\n", currentType);
    if (strcmp(currentType, "incompatible") == 0)
        printf("Type incompatibility detected in expression!\n");
    else if (strcmp(currentType, "undefined") == 0)
        printf("Undefined variable used in expression!\n");
    else
        printf("Expression is type compatible.\n");
    return 0;
}