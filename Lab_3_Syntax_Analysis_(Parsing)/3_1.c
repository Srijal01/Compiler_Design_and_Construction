//Write a program to check whether a given grammar is left recursive or not.
#include <stdio.h>
#include <string.h>
int main() 
{
    char production[50];
    char non_terminal;
    int i, flag = 0;
    size_t len;
    printf("Enter production (e.g., A->Aa|b): ");
    scanf("%s", production);
    non_terminal = production[0];
    if (production[1] != '-' || production[2] != '>') 
    {
        printf("Invalid production format.\n");
        return 0;
    }
    len = strlen(production);
    for (i = 3; i < (int)len; i++) 
    {
        if (production[i] == non_terminal && (i == 3 || production[i - 1] == '|')) 
        {
            flag = 1;
            break;
        }
    }
    if (flag)
        printf("The grammar is LEFT RECURSIVE.\n");
    else
        printf("The grammar is NOT left recursive.\n");

    return 0;
}