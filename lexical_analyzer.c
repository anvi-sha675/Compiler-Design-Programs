#include <stdio.h>
#include <ctype.h>
#include <string.h>

char keywords[32][10] = {
    "auto","break","case","char","const","continue","default","do",
    "double","else","enum","extern","float","for","goto","if",
    "int","long","register","return","short","signed","sizeof",
    "static","struct","switch","typedef","union","unsigned",
    "void","volatile","while"
};
int isKeyword(char *str) {
    for (int i = 0; i < 32; i++) {
        if (strcmp(str, keywords[i]) == 0)
            return 1;
    }
    return 0;
}
int isOperator(char ch) {
    return (ch == '+' || ch == '-' || ch == '*' || ch == '/' ||
            ch == '=' || ch == '<' || ch == '>' || ch == '%');
}
int isSeparator(char ch) {
    return (ch == ',' || ch == ';' || ch == '(' || ch == ')' ||
            ch == '{' || ch == '}' || ch == '[' || ch == ']');
}

int main() {
    FILE *fp;
    char ch, buffer[50];
    int i = 0;
    fp = fopen("input.c", "r");
    if (fp == NULL) {
        printf("Cannot open file\n");
        return 0;
    }
    while ((ch = fgetc(fp)) != EOF) {
        if (isspace(ch))
            continue;
        if (isalpha(ch) || ch == '_') {
            buffer[i++] = ch;
            while (isalnum(ch = fgetc(fp)) || ch == '_') {
                buffer[i++] = ch;
            }
            buffer[i] = '\0';
            i = 0;
            fseek(fp, -1, SEEK_CUR);
            if (isKeyword(buffer))
                printf("Keyword    : %s\n", buffer);
            else
                printf("Identifier : %s\n", buffer);
        }
        else if (isdigit(ch)) {
            buffer[i++] = ch;
            while (isdigit(ch = fgetc(fp))) {
                buffer[i++] = ch;
            }
            buffer[i] = '\0';
            i = 0;
            fseek(fp, -1, SEEK_CUR);

            printf("Number     : %s\n", buffer);
        }
        else if (isOperator(ch)) {
            printf("Operator   : %c\n", ch);
        }
        else if (isSeparator(ch)) {
            printf("Separator  : %c\n", ch);
        }
        else if (ch == '"') {
            printf("String     : ");
            while ((ch = fgetc(fp)) != '"' && ch != EOF) {
                printf("%c", ch);
            }
            printf("\n");
        }
        else if (ch == '/') {
            char next = fgetc(fp);
            if (next == '/') {
                printf("Comment    : ");
                while ((ch = fgetc(fp)) != '\n' && ch != EOF) {
                    printf("%c", ch);
                }
                printf("\n");
            } else {
                fseek(fp, -1, SEEK_CUR);
                printf("Operator   : /\n");
            }
        }
        else {
            printf("Unknown    : %c\n", ch);
        }
    }
    fclose(fp);
    return 0;
}
