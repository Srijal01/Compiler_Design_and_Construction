//Implement a DFA that accepts all strings over {0,1} ending with 01.
#include <stdio.h>
#include <string.h>
int isAccepted(char *str) 
{
    int state = 0;
    int i;
    for (i = 0; str[i] != '\0'; i++) 
    {
        char ch = str[i];
        if (ch != '0' && ch != '1') 
        {
            return 0;
        }
        switch (state) 
        {
            case 0:
                if (ch == '0')
                    state = 1;
                else
                    state = 0;
                break;
            case 1:
                if (ch == '0')
                    state = 1;
                else
                    state = 2;
                break;
            case 2:
                if (ch == '0')
                    state = 1;
                else
                    state = 0;
                break;
        }
    }
    if (state == 2)
        return 1;
    else
        return 0;
}
int main() 
{
    char str[100];
    printf("Enter a binary string: ");
    scanf("%s", str);
    if (isAccepted(str))
        printf("String accepted (ends with 01)\n");
    else
        printf("String rejected (does not end with 01)\n");
    return 0;
}
