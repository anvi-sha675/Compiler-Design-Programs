#include <stdio.h>
#include <string.h>
#include <ctype.h>
void stringLength(char str[]);
void stringCopy(char str[]);
void stringConcat(char str1[], char str2[]);
void stringCompare(char str1[], char str2[]);
void stringReverse(char str[]);
void stringUppercase(char str[]);
void stringLowercase(char str[]);
int main() {
    int choice;
    char str1[100], str2[100];
    do {
        printf("\n====== STRING OPERATIONS MENU ======\n");
        printf("1. String Length\n");
        printf("2. String Copy\n");
        printf("3. String Concatenation\n");
        printf("4. String Comparison\n");
        printf("5. String Reverse\n");
        printf("6. Convert to Uppercase\n");
        printf("7. Convert to Lowercase\n");
        printf("8. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();
        switch (choice) {
            case 1:
                printf("Enter string: ");
                gets(str1);
                stringLength(str1);
                break;
            case 2:
                printf("Enter string: ");
                gets(str1);
                stringCopy(str1);
                break;
            case 3:
                printf("Enter first string: ");
                gets(str1);
                printf("Enter second string: ");
                gets(str2);
                stringConcat(str1, str2);
                break;
            case 4:
                printf("Enter first string: ");
                gets(str1);
                printf("Enter second string: ");
                gets(str2);
                stringCompare(str1, str2);
                break;
            case 5:
                printf("Enter string: ");
                gets(str1);
                stringReverse(str1);
                break;
            case 6:
                printf("Enter string: ");
                gets(str1);
                stringUppercase(str1);
                break;
            case 7:
                printf("Enter string: ");
                gets(str1);
                stringLowercase(str1);
                break;
            case 8:
                printf("Exiting program...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 8);
    return 0;
}

void stringLength(char str[]) {
    printf("Length: %lu\n", strlen(str));            //unsigned long
}

void stringCopy(char str[]) {
    char copy[100];
    strcpy(copy, str);
    printf("Copied string: %s\n", copy);
}

void stringConcat(char str1[], char str2[]) {
    strcat(str1, str2);
    printf("Concatenated string: %s\n", str1);
}

void stringCompare(char str1[], char str2[]) {
    if (strcmp(str1, str2) == 0)
        printf("Strings are equal\n");
    else
        printf("Strings are not equal\n");
}

void stringReverse(char str[]) {
    strrev(str);
    printf("Reversed string: %s\n", str);
}

void stringUppercase(char str[]) {
    for (int i = 0; str[i] != '\0'; i++)
        str[i] = toupper(str[i]);
    printf("Uppercase string: %s\n", str);
}

void stringLowercase(char str[]) {
    for (int i = 0; str[i] != '\0'; i++)
        str[i] = tolower(str[i]);
    printf("Lowercase string: %s\n", str);
}
