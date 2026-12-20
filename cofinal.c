#include <stdio.h>
#include <string.h>

struct TAC{
    char res[10], op1[10], op[2], op2[10];
    int active;
} t[20];

int used(char x[], int n, int k){
    for(int i=k+1;i<n;i++){
        if(strcmp(t[i].op1,x)==0 ||
           strcmp(t[i].op2,x)==0)
            return 1;
    }
    return 0;
}

int main(){

    int n;

    printf("Enter number of statements: ");
    scanf("%d",&n);

    printf("Enter TAC:\n");

    for(int i=0;i<n;i++){

        // input format:
        // t1 a + b

        scanf("%s %s %s %s",
              t[i].res,
              t[i].op1,
              t[i].op,
              t[i].op2);

        t[i].active=1;
    }

    // Dead Code Elimination
    for(int i=0;i<n;i++){

        if(t[i].res[0]=='t' &&
           !used(t[i].res,n,i))

            t[i].active=0;
    }

    printf("\nOptimized Code:\n");

    for(int i=0;i<n;i++){

        if(t[i].active){

            printf("%s = %s %s %s\n",
                   t[i].res,
                   t[i].op1,
                   t[i].op,
                   t[i].op2);
        }
    }

    return 0;
}