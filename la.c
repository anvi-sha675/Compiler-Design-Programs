#include <stdio.h>
#include <ctype.h>
#include <string.h>

char keywords[][10] = {
    "int","float","char","if","else","while","for","return","void","double"
};

int isKeyword(char word[]) {
    for(int i=0;i<10;i++){
        if(strcmp(word,keywords[i])==0)
            return 1;
    }
    return 0;
}

int main() {
    FILE *fp;
    char ch, word[50];
    int i=0;

    fp=fopen("input.c","r");

    if(fp==NULL){
        printf("File not found\n");
        return 0;
    }

    while((ch=fgetc(fp))!=EOF){

        if(isalpha(ch)){            // identifier or keyword
            word[i++]=ch;

            while(isalnum(ch=fgetc(fp))){
                word[i++]=ch;
            }

            word[i]='\0';
            i=0;

            if(isKeyword(word))
                printf("Keyword: %s\n",word);
            else
                printf("Identifier: %s\n",word);

            fseek(fp,-1,SEEK_CUR);
        }

        else if(isdigit(ch)){       // number
            printf("Number: %c\n",ch);
        }

        else if(ch=='+'||ch=='-'||ch=='*'||ch=='/'||ch=='='){
            printf("Operator: %c\n",ch);
        }

        else if(ch=='('||ch==')'||ch=='{'||ch=='}'||ch==';'||ch==','){
            printf("Separator: %c\n",ch);
        }
    }

    fclose(fp);
    return 0;
}