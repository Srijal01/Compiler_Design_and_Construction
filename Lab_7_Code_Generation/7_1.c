//Write a program to generate target code from three-address code using a simple register allocation algorithm.
#include <stdio.h>
#include <string.h>
#define MAX 100
#define REG_COUNT 4
typedef struct {
    char res[10];
    char arg1[10];
    char op[10];
    char arg2[10];
} Instruction;
typedef struct {
    char var[10];
    char reg[5];
} Register;
int main() 
{
    int n, i, j;
    Instruction tac[MAX];
    Register regTable[MAX];
    char registers[REG_COUNT][5] = {"R0", "R1", "R2", "R3"};
    int regUsed[REG_COUNT] = {0};
    printf("Enter number of instructions: ");
    scanf("%d", &n);
    getchar();
    printf("Enter instructions in format: res = arg1 op arg2\n");
    for (i = 0; i < n; i++) 
    {
        char temp[50];
        fgets(temp, sizeof(temp), stdin);
        sscanf(temp, "%s = %s %s %s", tac[i].res, tac[i].arg1, tac[i].op, tac[i].arg2);
    }
    int regCount = 0;
    printf("\nTarget Code:\n");
    for (i = 0; i < n; i++) 
    {
        char resReg[5], arg1Reg[5], arg2Reg[5];
        strcpy(arg1Reg, "");
        for (j = 0; j < regCount; j++) 
        {
            if (strcmp(regTable[j].var, tac[i].arg1) == 0) 
            {
                strcpy(arg1Reg, regTable[j].reg);
                break;
            }
        }
        if (strlen(arg1Reg) == 0) 
        {
            if (regCount < REG_COUNT) 
            {
                strcpy(regTable[regCount].var, tac[i].arg1);
                strcpy(regTable[regCount].reg, registers[regCount]);
                strcpy(arg1Reg, registers[regCount]);
                regUsed[regCount] = 1;
                regCount++;
            } 
            else 
            {
                strcpy(arg1Reg, "R0");
                strcpy(regTable[0].var, tac[i].arg1);
            }
        }
        strcpy(arg2Reg, "");
        for (j = 0; j < regCount; j++) 
        {
            if (strcmp(regTable[j].var, tac[i].arg2) == 0) 
            {
                strcpy(arg2Reg, regTable[j].reg);
                break;
            }
        }
        if (strlen(arg2Reg) == 0) 
        {
            if (regCount < REG_COUNT) 
            {
                strcpy(regTable[regCount].var, tac[i].arg2);
                strcpy(regTable[regCount].reg, registers[regCount]);
                strcpy(arg2Reg, registers[regCount]);
                regUsed[regCount] = 1;
                regCount++;
            } 
            else 
            {
                strcpy(arg2Reg, "R1");
                strcpy(regTable[1].var, tac[i].arg2);
            }
        }
        strcpy(resReg, arg1Reg);
        strcpy(regTable[0].var, tac[i].res);
        printf("MOV %s, %s\n", resReg, arg1Reg);
        if (strcmp(tac[i].op, "+") == 0)
            printf("ADD %s, %s\n", resReg, arg2Reg);
        else if (strcmp(tac[i].op, "-") == 0)
            printf("SUB %s, %s\n", resReg, arg2Reg);
        else if (strcmp(tac[i].op, "*") == 0)
            printf("MUL %s, %s\n", resReg, arg2Reg);
        else if (strcmp(tac[i].op, "/") == 0)
            printf("DIV %s, %s\n", resReg, arg2Reg);
    }
    return 0;
}