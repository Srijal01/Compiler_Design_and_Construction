//Write a program to simulate the working of a lexical analyzer (without using tools).
#include <stdio.h>
#include <ctype.h>
#include <string.h>
char keywords[20][10] = {
    "if", "else", "while", "do", "break", "continue",
    "int", "double", "float", "return", "char", "case",
    "sizeof", "long", "short", "typedef", "switch",
    "unsigned", "void", "static"
};
int isKeyword(char *word) 
{
    for (int i = 0; i < 20; i++) 
    {
        if (strcmp(keywords[i], word) == 0)
            return 1;
    }
    return 0;
}
int main() 
{
    char ch, buffer[20];
    FILE *fp;
    int j = 0;
    fp = fopen("input.c", "r");
    if (fp == NULL) 
    {
        printf("Error: cannot open file.\n");
        return 0;
    }
    while ((ch = fgetc(fp)) != EOF) 
    {
        if (isalpha(ch)) 
        {
            buffer[j++] = ch;
            while (isalnum(ch = fgetc(fp)) || ch == '_')
                buffer[j++] = ch;
            buffer[j] = '\0';
            j = 0;
            if (isKeyword(buffer))
                printf("Keyword: %s\n", buffer);
            else
                printf("Identifier: %s\n", buffer);
            ungetc(ch, fp);
        }
        else if (isdigit(ch)) 
        {
            buffer[j++] = ch;
            while (isdigit(ch = fgetc(fp)))
                buffer[j++] = ch;
            buffer[j] = '\0';
            j = 0;
            printf("Number: %s\n", buffer);
            ungetc(ch, fp);
        }
        else if (ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '=' || ch == '<' || ch == '>' || ch == '!') 
        {
            printf("Operator: %c\n", ch);
        }
        else if (ch == '(' || ch == ')' || ch == '{' || ch == '}' || ch == '[' || ch == ']' || ch == ';' || ch == ',' ) 
        {
            printf("Special symbol: %c\n", ch);
        }
        else if (ch == ' ' || ch == '\t' || ch == '\n')
            continue;
        else 
        {
            printf("Unknown: %c\n", ch);
        }
    }
    fclose(fp);
    return 0;
}