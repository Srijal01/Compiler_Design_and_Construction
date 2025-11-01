//Write a program to construct FIRST and FOLLOW sets of a given grammar.
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#define MAX 20
char production[MAX][MAX];
char first[MAX][MAX];
char follow[MAX][MAX];
int n;
void findFirst(char *, char);
void findFollow(char *, char);
int addToResult(char *, char);
int main() 
{
    int i;
    char ch;
    printf("Enter number of productions: ");
    scanf("%d", &n);
    printf("Enter productions (e.g. E=TR or T=+TR or F=(E)):\n");
    for (i = 0; i < n; i++) 
    {
        scanf("%s", production[i]);
    }
    for (i = 0; i < n; i++) 
    {
        ch = production[i][0];
        findFirst(first[i], ch);
    }
    for (i = 0; i < n; i++) 
    {
        ch = production[i][0];
        findFollow(follow[i], ch);
    }
    printf("\nFIRST sets:\n");
    for (i = 0; i < n; i++) 
    {
        printf("FIRST(%c) = { %s }\n", production[i][0], first[i]);
    }
    printf("\nFOLLOW sets:\n");
    for (i = 0; i < n; i++) 
    {
        printf("FOLLOW(%c) = { %s }\n", production[i][0], follow[i]);
    }
    return 0;
}
int addToResult(char *result, char val) 
{
    int i;
    for (i = 0; result[i] != '\0'; i++) 
    {
        if (result[i] == val)
            return 0;
    }
    result[i] = val;
    result[i + 1] = '\0';
    return 1;
}
void findFirst(char *result, char c) 
{
    int i, j;
    char subresult[MAX];
    subresult[0] = '\0';
    if (!isupper(c)) 
    {
        addToResult(result, c);
        return;
    }
    for (i = 0; i < n; i++) 
    {
        if (production[i][0] == c) 
        {
            if (production[i][2] == '#')
                addToResult(result, '#');
            else 
            {
                int k = 2;
                while (production[i][k] != '\0') 
                {
                    subresult[0] = '\0';
                    findFirst(subresult, production[i][k]);
                    for (j = 0; subresult[j] != '\0'; j++)
                        addToResult(result, subresult[j]);
                    if (strchr(subresult, '#') == NULL)
                        break;
                    k++;
                }
            }
        }
    }
}
void findFollow(char *result, char c) 
{
    int i, j;
    char subresult[MAX];
    subresult[0] = '\0';
    if (production[0][0] == c)
        addToResult(result, '$');
    for (i = 0; i < n; i++) 
    {
        for (j = 2; production[i][j] != '\0'; j++) 
        {
            if (production[i][j] == c) 
            {
                if (production[i][j + 1] != '\0') 
                {
                    subresult[0] = '\0';
                    findFirst(subresult, production[i][j + 1]);
                    for (int k = 0; subresult[k] != '\0'; k++) 
                    {
                        if (subresult[k] != '#')
                            addToResult(result, subresult[k]);
                    }
                    if (strchr(subresult, '#') != NULL)
                        findFollow(result, production[i][0]);
                } 
                else if (production[i][0] != c) 
                {
                    findFollow(result, production[i][0]);
                }
            }
        }
    }
}