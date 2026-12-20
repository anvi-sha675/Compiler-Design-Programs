#include <stdio.h>
#include <string.h>
#include <ctype.h>

char prod[10][10];
char first[10], follow[10];
int n;

void findFirst(char c)
{
    for (int i = 0; i < n; i++)
    {
        if (prod[i][0] == c)
        {
            if (!isupper(prod[i][3]))
                printf("%c ", prod[i][3]);
            else
                findFirst(prod[i][3]);
        }
    }
}

void findFollow(char c)
{
    if (prod[0][0] == c)
        printf("$ ");

    for (int i = 0; i < n; i++)
    {
        for (int j = 3; prod[i][j] != '\0'; j++)
        {
            if (prod[i][j] == c)
            {
                if (prod[i][j + 1] != '\0')
                    printf("%c ", prod[i][j + 1]);
            }
        }
    }
}

int main()
{
    printf("Enter number of productions: ");
    scanf("%d", &n);

    printf("Enter productions (A->aB):\n");
    for (int i = 0; i < n; i++)
    {
        scanf("%s", prod[i]);
    }

    printf("\nFIRST sets:\n");
    for (int i = 0; i < n; i++)
    {
        printf("FIRST(%c) = { ", prod[i][0]);
        findFirst(prod[i][0]);
        printf("}\n");
    }

    printf("\nFOLLOW sets:\n");
    for (int i = 0; i < n; i++)
    {
        printf("FOLLOW(%c) = { ", prod[i][0]);
        findFollow(prod[i][0]);
        printf("}\n");
    }

    return 0;
}