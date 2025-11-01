//Write a program to eliminate left recursion from a grammar.
#include <stdio.h>
#include <string.h>
#include <ctype.h>
void eliminateLeftRecursion(char nonTerminal, char productions[10][10], int n) 
{
    char alpha[10][10], beta[10][10];
    int aCount = 0, bCount = 0;
    for (int i = 0; i < n; i++) 
    {
        if (productions[i][0] == nonTerminal) 
        {
            strcpy(alpha[aCount++], productions[i] + 1);
        } 
        else 
        {
            strcpy(beta[bCount++], productions[i]);
        }
    }
    if (aCount == 0) 
    {
        printf("No left recursion found for %c.\n", nonTerminal);
        return;
    }
    printf("\nAfter eliminating left recursion:\n");
    printf("%c -> ", nonTerminal);
    for (int i = 0; i < bCount; i++) 
    {
        printf("%s%c' ", beta[i], nonTerminal);
        if (i != bCount - 1)
            printf("| ");
    }
    printf("\n%c' -> ", nonTerminal);
    for (int i = 0; i < aCount; i++) 
    {
        printf("%s%c' ", alpha[i], nonTerminal);
        if (i != aCount - 1)
            printf("| ");
    }
    printf("| E\n");
}
int main() 
{
    char nonTerminal;
    char productions[10][10];
    int n;
    printf("Enter the non-terminal: ");
    scanf(" %c", &nonTerminal);
    printf("Enter number of productions: ");
    scanf("%d", &n);
    printf("Enter productions (without spaces):\n");
    for (int i = 0; i < n; i++) 
    {
        printf("%c -> ", nonTerminal);
        scanf("%s", productions[i]);
    }
    eliminateLeftRecursion(nonTerminal, productions, n);
    return 0;
}