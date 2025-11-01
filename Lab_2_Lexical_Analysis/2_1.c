//Implement a DFA that accepts a valid identifier in C.
#include <stdio.h>
#include <ctype.h>
#include <string.h>
int isValidIdentifier(char *str) 
{
    int state = 0;
    int i = 0;
    if (str[0] == '\0')
        return 0;
    if (isalpha(str[i]) || str[i] == '_')
        state = 1;
    else
        return 0;
    i++;
    while (str[i] != '\0') 
    {
        if (isalnum(str[i]) || str[i] == '_')
            state = 1;
        else
            return 0;
        i++;
    }
    return (state == 1);
}
int main() 
{
    char input[100];
    printf("Enter an identifier: ");
    scanf("%s", input);
    if (isValidIdentifier(input))
        printf("Valid Identifier\n");
    else
        printf("Invalid Identifier\n");
    return 0;
}