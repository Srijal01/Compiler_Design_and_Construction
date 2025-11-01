//Write a program to perform constant folding and constant propagation.
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#define MAX 100
typedef struct {
    char name;
    int value;
    int isConst;
} Symbol;
Symbol table[MAX];
int symCount = 0;
void setConst(char name, int value) 
{
    for (int i = 0; i < symCount; i++) 
    {
        if (table[i].name == name) 
        {
            table[i].value = value;
            table[i].isConst = 1;
            return;
        }
    }
    table[symCount].name = name;
    table[symCount].value = value;
    table[symCount].isConst = 1;
    symCount++;
}
int getConst(char name, int *isConst) 
{
    for (int i = 0; i < symCount; i++) 
    {
        if (table[i].name == name) 
        {
            *isConst = table[i].isConst;
            return table[i].value;
        }
    }
    *isConst = 0;
    return 0;
}
void stripSpaces(char *s) 
{
    char *d = s;
    for (char *p = s; *p; p++) 
    {
        if (!isspace((unsigned char)*p)) 
        {
            *d++ = *p;
        }
    }
    *d = '\0';
}
int evalInt(int a, char op, int b) 
{
    switch (op) 
    {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': return b != 0 ? a / b : 0;
    }
    return 0;
}
int findOperatorPos(const char *s) 
{
    for (int i = 0; s[i]; i++) 
    {
        if ((s[i] == '+' || s[i] == '-' || s[i] == '*' || s[i] == '/')) 
        {
            if (i == 0) continue;
            return i;
        }
    }
    return -1;
}
void processLine(char *line) 
{
    stripSpaces(line);
    if (strlen(line) == 0) return;
    char *eq = strchr(line, '=');
    if (!eq || eq == line) 
    {
        printf("%s\t(invalid)\n", line);
        return;
    }
    char lhs = line[0];
    if (!isalpha(lhs)) 
    {
        printf("%s\t(invalid LHS)\n", line);
        return;
    }
    char rhs[200];
    strcpy(rhs, eq + 1);
    int opPos = findOperatorPos(rhs);
    if (opPos == -1) 
    {
        if (isdigit((unsigned char)rhs[0]) || (rhs[0] == '-' && isdigit((unsigned char)rhs[1]))) 
        {
            int val = atoi(rhs);
            setConst(lhs, val);
            printf("%c = %d\t// constant assignment\n", lhs, val);
        } 
        else if (isalpha((unsigned char)rhs[0]) && strlen(rhs) == 1) 
        {
            int isC = 0, val = getConst(rhs[0], &isC);
            if (isC) 
            {
                setConst(lhs, val);
                printf("%c = %d\t// constant propagation\n", lhs, val);
            } 
            else 
            {
                printf("%c = %s\n", lhs, rhs);
            }
        } 
        else 
        {
            printf("%s\t(invalid RHS)\n", line);
        }
        return;
    }
    char op = rhs[opPos];
    char leftPart[100], rightPart[100];
    strncpy(leftPart, rhs, opPos);
    leftPart[opPos] = '\0';
    strcpy(rightPart, rhs + opPos + 1);
    int leftIsNum = 0, leftVal = 0;
    if (leftPart[0] != '\0' && (isdigit((unsigned char)leftPart[0]) || (leftPart[0] == '-' && isdigit((unsigned char)leftPart[1])))) 
    {
        leftIsNum = 1;
        leftVal = atoi(leftPart);
    } 
    else if (leftPart[0] != '\0' && isalpha((unsigned char)leftPart[0]) && strlen(leftPart) == 1) 
    {
        leftVal = getConst(leftPart[0], &leftIsNum);
    } 
    else 
    {
        printf("%s\t(invalid operand)\n", line);
        return;
    }
    int rightIsNum = 0, rightVal = 0;
    if (rightPart[0] != '\0' && (isdigit((unsigned char)rightPart[0]) || (rightPart[0] == '-' && isdigit((unsigned char)rightPart[1])))) 
    {
        rightIsNum = 1;
        rightVal = atoi(rightPart);
    } 
    else if (rightPart[0] != '\0' && isalpha((unsigned char)rightPart[0]) && strlen(rightPart) == 1) 
    {
        rightVal = getConst(rightPart[0], &rightIsNum);
    } 
    else 
    {
        printf("%s\t(invalid operand)\n", line);
        return;
    }
    if (leftIsNum && rightIsNum) 
    {
        int res = evalInt(leftVal, op, rightVal);
        setConst(lhs, res);
        printf("%c = %d\t// constant folding\n", lhs, res);
    }
    else 
    {
        char printedRhs[200];
        char leftStr[50], rightStr[50];
        if (leftIsNum) sprintf(leftStr, "%d", leftVal);
        else sprintf(leftStr, "%c", leftPart[0]);
        if (rightIsNum) sprintf(rightStr, "%d", rightVal);
        else sprintf(rightStr, "%c", rightPart[0]);
        printf("%c = %s %c %s\t// after propagation (if any)\n", lhs, leftStr, op, rightStr);
    }
}
int main() 
{
    int n;
    char buffer[256];
    printf("Enter number of statements: ");
    if (scanf("%d", &n) != 1) return 0;
    getchar();
    printf("Enter expressions (one per line), e.g. a=2+3 or b=a+4:\n");
    for (int i = 0; i < n; i++) 
    {
        if (!fgets(buffer, sizeof(buffer), stdin)) break;
        buffer[strcspn(buffer, "\n")] = '\0';
        if (strlen(buffer) == 0) { i--; continue; } 
        processLine(buffer);
    }
    printf("\nFinal Symbol Table:\n");
    printf("-------------------------\n");
    printf("Variable\tValue\n");
    printf("-------------------------\n");
    for (int i = 0; i < symCount; i++) 
    {
        printf("%c\t\t%d\n", table[i].name, table[i].value);
    }
    printf("-------------------------\n");
    return 0;
}