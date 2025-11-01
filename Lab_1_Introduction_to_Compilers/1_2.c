//Write a program to count the number of keywords, identifiers, operators, and special symbols in a source code.
#include <stdio.h>
#include <string.h>
#include <ctype.h>
char keywords[20][10] = {
    "if", "else", "while", "do", "break", "continue", "int", "double",
    "float", "return", "char", "case", "sizeof", "long", "short",
    "typedef", "switch", "unsigned", "void", "static"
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
    FILE *fp;
    char ch, buffer[20];
    int j = 0;
    int kw = 0, id = 0, op = 0, sp = 0;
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
                kw++;
            else
                id++;
            ungetc(ch, fp);
        }
        else if (ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '=' || ch == '<' || ch == '>' || ch == '!' || ch == '&' || ch == '|' || ch == '%') 
        {
            op++;
        }
        else if (ch == '(' || ch == ')' || ch == '{' || ch == '}' || ch == '[' || ch == ']' || ch == ';' || ch == ',' || ch == '#') 
        {
            sp++;
        }
        else if (isdigit(ch) || ch == ' ' || ch == '\t' || ch == '\n')
            continue;
    }
    fclose(fp);
    printf("Total Keywords: %d\n", kw);
    printf("Total Identifiers: %d\n", id);
    printf("Total Operators: %d\n", op);
    printf("Total Special Symbols: %d\n", sp);
    return 0;
}