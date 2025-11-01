//Write a program to implement a symbol table with insertion, deletion, and searching operations.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define MAX 50
struct Symbol 
{
    char name[20];
    char type[10];
    int address;
};
struct Symbol table[MAX];
int count = 0;
void insert() 
{
    if (count == MAX) 
    {
        printf("\nSymbol table full!\n");
        return;
    }
    char name[20], type[10];
    int address;
    printf("\nEnter symbol name: ");
    scanf("%s", name);
    printf("Enter symbol type: ");
    scanf("%s", type);
    printf("Enter address: ");
    scanf("%d", &address);
    for (int i = 0; i < count; i++) 
    {
        if (strcmp(table[i].name, name) == 0) 
        {
            printf("\nSymbol already exists!\n");
            return;
        }
    }
    strcpy(table[count].name, name);
    strcpy(table[count].type, type);
    table[count].address = address;
    count++;
    printf("\nSymbol inserted successfully!\n");
}
void display() 
{
    if (count == 0) 
    {
        printf("\nSymbol table is empty!\n");
        return;
    }
    printf("\n-------------------------------");
    printf("\n%-15s %-10s %-10s", "Name", "Type", "Address");
    printf("\n-------------------------------");
    for (int i = 0; i < count; i++) 
    {
        printf("\n%-15s %-10s %-10d", table[i].name, table[i].type, table[i].address);
    }
    printf("\n-------------------------------\n");
}
void search() 
{
    if (count == 0) 
    {
        printf("\nSymbol table is empty!\n");
        return;
    }
    char name[20];
    printf("\nEnter symbol name to search: ");
    scanf("%s", name);
    for (int i = 0; i < count; i++) 
    {
        if (strcmp(table[i].name, name) == 0) 
        {
            printf("\nSymbol found!\n");
            printf("Name: %s\nType: %s\nAddress: %d\n", 
                    table[i].name, table[i].type, table[i].address);
            return;
        }
    }
    printf("\nSymbol not found!\n");
}
void deleteSymbol() 
{
    if (count == 0) 
    {
        printf("\nSymbol table is empty!\n");
        return;
    }
    char name[20];
    printf("\nEnter symbol name to delete: ");
    scanf("%s", name);
    for (int i = 0; i < count; i++) 
    {
        if (strcmp(table[i].name, name) == 0) 
        {
            for (int j = i; j < count - 1; j++) 
            {
                table[j] = table[j + 1];
            }
            count--;
            printf("\nSymbol deleted successfully!\n");
            return;
        }
    }
    printf("\nSymbol not found!\n");
}
int main() 
{
    int choice;
    while (1) 
    {
        printf("\n===== SYMBOL TABLE MENU =====");
        printf("\n1. Insert Symbol");
        printf("\n2. Display Symbol Table");
        printf("\n3. Search Symbol");
        printf("\n4. Delete Symbol");
        printf("\n5. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);
        switch (choice) 
        {
            case 1: insert(); break;
            case 2: display(); break;
            case 3: search(); break;
            case 4: deleteSymbol(); break;
            case 5: exit(0);
            default: printf("\nInvalid choice!\n");
        }
    }
    return 0;
}