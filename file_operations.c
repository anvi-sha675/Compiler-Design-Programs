#include <stdio.h>
#include <stdlib.h>
void createFile();
void writeFile();
void appendFile();
void readFile();
void copyFile();
void deleteFile();
int main() {
    int choice;
    do {
        printf("\n====== FILE HANDLING MENU ======\n");
        printf("1. Create File\n");
        printf("2. Write to File\n");
        printf("3. Append to File\n");
        printf("4. Read File\n");
        printf("5. Copy File\n");
        printf("6. Delete File\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();
        switch (choice) {
            case 1: createFile(); break;
            case 2: writeFile(); break;
            case 3: appendFile(); break;
            case 4: readFile(); break;
            case 5: copyFile(); break;
            case 6: deleteFile(); break;
            case 7: printf("Exiting program...\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 7);
    return 0;
}

void createFile() {
    FILE *fp;
    char filename[50];
    printf("Enter filename: ");
    gets(filename);
    fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("File creation failed!\n");
        return;
    }
    printf("File created successfully.\n");
    fclose(fp);
}

void writeFile() {
    FILE *fp;
    char filename[50], data[200];
    printf("Enter filename: ");
    gets(filename);
    fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("File not found!\n");
        return;
    }
    printf("Enter data to write:\n");
    gets(data);
    fputs(data, fp);
    printf("Data written successfully.\n");
    fclose(fp);
}

void appendFile() {
    FILE *fp;
    char filename[50], data[200];
    printf("Enter filename: ");
    gets(filename);
    fp = fopen(filename, "a");
    if (fp == NULL) {
        printf("File not found!\n");
        return;
    }
    printf("Enter data to append:\n");
    gets(data);
    fputs(data, fp);
    printf("Data appended successfully.\n");
    fclose(fp);
}

void readFile() {
    FILE *fp;
    char filename[50], ch;
    printf("Enter filename: ");
    gets(filename);
    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("File not found!\n");
        return;
    }
    printf("\nFile contents:\n");
    while ((ch = fgetc(fp)) != EOF)
        putchar(ch);
    fclose(fp);
}

void copyFile() {
    FILE *fs, *fd;
    char src[50], dest[50], ch;
    printf("Enter source filename: ");
    gets(src);
    printf("Enter destination filename: ");
    gets(dest);
    fs = fopen(src, "r");
    if (fs == NULL) {
        printf("Source file not found!\n");
        return;
    }
    fd = fopen(dest, "w");
    while ((ch = fgetc(fs)) != EOF)
        fputc(ch, fd);
    printf("File copied successfully.\n");
    fclose(fs);
    fclose(fd);
}

void deleteFile() {
    char filename[50];
    printf("Enter filename to delete: ");
    gets(filename);
    if (remove(filename) == 0)
        printf("File deleted successfully.\n");
    else
        printf("Unable to delete file.\n");
}
