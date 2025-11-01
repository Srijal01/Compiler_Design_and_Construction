//Implement a program to remove comments (single-line and multi-line) from a given source code.
#include <stdio.h>
#include <stdlib.h>
int main() 
{
    FILE *fp_in, *fp_out;
    char ch, next;
    fp_in = fopen("input3.c", "r");
    fp_out = fopen("output3.c", "w");
    if (fp_in == NULL || fp_out == NULL) 
    {
        printf("Error: Cannot open file.\n");
        return 1;
    }
    while ((ch = fgetc(fp_in)) != EOF) 
    {
        if (ch == '/') 
        {
            next = fgetc(fp_in);
            if (next == '/') 
            {
                while ((ch = fgetc(fp_in)) != EOF && ch != '\n');
                fputc('\n', fp_out);
            }
            else if (next == '*') 
            {
                while ((ch = fgetc(fp_in)) != EOF) 
                {
                    if (ch == '*') 
                    {
                        next = fgetc(fp_in);
                        if (next == '/')
                            break;
                        else
                            ungetc(next, fp_in);
                    }
                }
            }
            else 
            {
                fputc(ch, fp_out);
                fputc(next, fp_out);
            }
        }
        else 
        {
            fputc(ch, fp_out);
        }
    }
    fclose(fp_in);
    fclose(fp_out);
    printf("Comments removed successfully. Output saved to 'output3.c'\n");
    return 0;
}