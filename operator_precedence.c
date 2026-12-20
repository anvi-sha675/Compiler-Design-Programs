#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 30

char prod[MAX][50], expanded[MAX][50];
char nonT[MAX];
char T[MAX][10];

int ntc=0, tc=0, pc=0;
int firstVT[MAX][MAX], lastVT[MAX][MAX];

// ---------- utility ----------
int isNT(char c){ return isupper(c); }

int findNT(char c){
    for(int i=0;i<ntc;i++)
        if(nonT[i]==c) return i;
    return -1;
}

int findT(char *s){
    for(int i=0;i<tc;i++)
        if(strcmp(T[i],s)==0) return i;
    return -1;
}

void addNT(char c){
    if(findNT(c)==-1)
        nonT[ntc++]=c;
}

void addT(char *s){
    if(findT(s)==-1)
        strcpy(T[tc++],s);
}

// ---------- expand ----------
void expand(int n){
    for(int i=0;i<n;i++){
        char lhs=prod[i][0];
        char rhs[50];
        strcpy(rhs,prod[i]+3);

        char *tok=strtok(rhs,"/");
        while(tok){
            sprintf(expanded[pc++],"%c->%s",lhs,tok);
            tok=strtok(NULL,"/");
        }
    }
}

// ---------- extract ----------
void extract(){
    for(int i=0;i<pc;i++){
        addNT(expanded[i][0]);

        for(int j=3;j<strlen(expanded[i]);j++){

            if(expanded[i][j]=='i' && expanded[i][j+1]=='d'){
                addT("id"); j++;
            }
            else if(!isNT(expanded[i][j])){
                char temp[2]={expanded[i][j],'\0'};
                addT(temp);
            }
        }
    }
    addT("$");
}

// ---------- FIRSTVT ----------
void computeFirstVT(){
    memset(firstVT,0,sizeof(firstVT));

    int changed=1;
    while(changed){
        changed=0;

        for(int i=0;i<pc;i++){
            int A=findNT(expanded[i][0]);

            for(int j=3;j<strlen(expanded[i]);j++){

                char temp[10];

                if(expanded[i][j]=='i' && expanded[i][j+1]=='d'){
                    strcpy(temp,"id");
                } else {
                    temp[0]=expanded[i][j]; temp[1]='\0';
                }

                if(!isNT(expanded[i][j])){
                    int t=findT(temp);
                    if(!firstVT[A][t]){
                        firstVT[A][t]=1;
                        changed=1;
                    }
                    break;
                }
                else{
                    int B=findNT(expanded[i][j]);

                    for(int k=0;k<tc;k++){
                        if(firstVT[B][k] && !firstVT[A][k]){
                            firstVT[A][k]=1;
                            changed=1;
                        }
                    }

                    if(j+1<strlen(expanded[i]) && !isNT(expanded[i][j+1])){
                        temp[0]=expanded[i][j+1]; temp[1]='\0';
                        int t=findT(temp);
                        if(!firstVT[A][t]){
                            firstVT[A][t]=1;
                            changed=1;
                        }
                    }
                    break;
                }
            }
        }
    }
}

// ---------- LASTVT ----------
void computeLastVT(){
    memset(lastVT,0,sizeof(lastVT));

    int changed=1;
    while(changed){
        changed=0;

        for(int i=0;i<pc;i++){
            int A=findNT(expanded[i][0]);
            int len=strlen(expanded[i]);

            for(int j=len-1;j>=3;j--){

                char temp[10];

                if(j>3 && expanded[i][j-1]=='i' && expanded[i][j]=='d'){
                    strcpy(temp,"id");
                } else {
                    temp[0]=expanded[i][j]; temp[1]='\0';
                }

                if(!isNT(expanded[i][j])){
                    int t=findT(temp);
                    if(!lastVT[A][t]){
                        lastVT[A][t]=1;
                        changed=1;
                    }
                    break;
                }
                else{
                    int B=findNT(expanded[i][j]);

                    for(int k=0;k<tc;k++){
                        if(lastVT[B][k] && !lastVT[A][k]){
                            lastVT[A][k]=1;
                            changed=1;
                        }
                    }

                    if(j-1>=3 && !isNT(expanded[i][j-1])){
                        temp[0]=expanded[i][j-1]; temp[1]='\0';
                        int t=findT(temp);
                        if(!lastVT[A][t]){
                            lastVT[A][t]=1;
                            changed=1;
                        }
                    }
                    break;
                }
            }
        }
    }
}

// ---------- build table ----------
void buildTable(){
    char table[30][30][5];

    for(int i=0;i<tc;i++)
        for(int j=0;j<tc;j++)
            strcpy(table[i][j],"-");

    int conflict = 0;

    for(int i=0;i<pc;i++){
        char *rhs = expanded[i]+3;

        for(int j=0;j<strlen(rhs)-1;j++){

            char a[10], b[10];

            if(rhs[j]=='i' && rhs[j+1]=='d'){
                strcpy(a,"id"); j++;
            } else { a[0]=rhs[j]; a[1]='\0'; }

            if(rhs[j+1]=='i' && rhs[j+2]=='d'){
                strcpy(b,"id");
            } else { b[0]=rhs[j+1]; b[1]='\0'; }

            int x=findT(a), y=findT(b);

            // = relation
            if(x!=-1 && y!=-1){
                if(strcmp(table[x][y],"-")!=0 && strcmp(table[x][y],"=")!=0)
                    conflict=1;
                strcpy(table[x][y],"=");
            }

            // < relation
            if(x!=-1 && isNT(rhs[j+1])){
                int B=findNT(rhs[j+1]);
                for(int k=0;k<tc;k++){
                    if(firstVT[B][k]){
                        if(strcmp(table[x][k],"-")!=0 && strcmp(table[x][k],"<")!=0)
                            conflict=1;
                        strcpy(table[x][k],"<");
                    }
                }
            }

            // > relation
            if(isNT(rhs[j]) && y!=-1){
                int B=findNT(rhs[j]);
                for(int k=0;k<tc;k++){
                    if(lastVT[B][k]){
                        if(strcmp(table[k][y],"-")!=0 && strcmp(table[k][y],">")!=0)
                            conflict=1;
                        strcpy(table[k][y],">");
                    }
                }
            }

            // special: a B b → a = b
            if(isNT(rhs[j+1]) && j+2<strlen(rhs)){
                char c[2]={rhs[j+2],'\0'};
                if(!isNT(rhs[j]) && !isNT(rhs[j+2])){
                    int x=findT(a), z=findT(c);
                    if(x!=-1 && z!=-1)
                        strcpy(table[x][z],"=");
                }
            }
        }
    }

    // $ handling
    int start=0, dollar=findT("$");

    for(int i=0;i<tc;i++)
        if(firstVT[start][i])
            strcpy(table[dollar][i],"<");

    for(int i=0;i<tc;i++)
        if(lastVT[start][i])
            strcpy(table[i][dollar],">");

    strcpy(table[dollar][dollar],"acc");

    // ---------- print ----------
    printf("\nOperator Precedence Table:\n\n     ");
    for(int i=0;i<tc;i++)
        printf("%-5s",T[i]);

    printf("\n");

    for(int i=0;i<tc;i++){
        printf("%-5s",T[i]);
        for(int j=0;j<tc;j++){
            printf("%-5s",table[i][j]);
        }
        printf("\n");
    }

    if(conflict)
        printf("\nConflict detected → Not a valid Operator Precedence Grammar\n");
}

// ---------- main ----------
int main(){
    int n;

    printf("Enter number of productions: ");
    scanf("%d",&n);

    printf("Enter productions:\n");
    for(int i=0;i<n;i++)
        scanf("%s",prod[i]);

    expand(n);
    extract();
    computeFirstVT();
    computeLastVT();
    buildTable();

    return 0;
}