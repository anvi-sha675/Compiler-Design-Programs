#include <stdio.h>
#include <string.h>

char input[20];
int i = 0;

// Grammar:
// S -> aA
// A -> bA | c

void A() {

    if(input[i] == 'b') {
        i++;
        A();
    }

    else if(input[i] == 'c') {
        i++;
    }

    else {
        printf("String Rejected\n");
    }
}

void S() {

    if(input[i] == 'a') {
        i++;
        A();
    }

    else {
        printf("String Rejected\n");
    }
}

int main() {

    printf("Enter string: ");
    scanf("%s", input);

    S();

    if(input[i] == '\0')
        printf("String Accepted\n");
    else
        printf("String Rejected\n");

    return 0;
}