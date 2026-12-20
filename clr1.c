#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 50

// Structure for LR(1) Item
typedef struct {
    char lhs;
    char rhs[20];
    int dot;
    char lookahead;
} Item;

Item items[200];
int itemCount = 0;

// Productions
char prod_lhs[MAX];
char prod_rhs[MAX][20];
int prod_count = 0;

// Function to add production
void addProduction(char *str) {
    prod_lhs[prod_count] = str[0];
    strcpy(prod_rhs[prod_count], str + 3);
    prod_count++;
}

// Check if item already exists
int exists(Item x) {
    for(int i = 0; i < itemCount; i++) {
        if(items[i].lhs == x.lhs &&
           strcmp(items[i].rhs, x.rhs) == 0 &&
           items[i].dot == x.dot &&
           items[i].lookahead == x.lookahead)
            return 1;
    }
    return 0;
}

// Add item
void addItem(Item x) {
    if(!exists(x)) {
        items[itemCount++] = x;
    }
}

// Closure function
void closure() {
    int changed = 1;
    while(changed) {
        changed = 0;
        for(int i = 0; i < itemCount; i++) {
            Item it = items[i];

            if(it.dot < strlen(it.rhs)) {
                char B = it.rhs[it.dot];

                if(isupper(B)) {
                    for(int j = 0; j < prod_count; j++) {
                        if(prod_lhs[j] == B) {
                            Item newItem;
                            newItem.lhs = B;
                            strcpy(newItem.rhs, prod_rhs[j]);
                            newItem.dot = 0;
                            newItem.lookahead = it.lookahead;

                            if(!exists(newItem)) {
                                addItem(newItem);
                                changed = 1;
                            }
                        }
                    }
                }
            }
        }
    }
}

// Print items
void printItems() {
    for(int i = 0; i < itemCount; i++) {
        printf("%c -> ", items[i].lhs);

        for(int j = 0; j < strlen(items[i].rhs); j++) {
            if(j == items[i].dot)
                printf(".");
            printf("%c", items[i].rhs[j]);
        }

        if(items[i].dot == strlen(items[i].rhs))
            printf(".");

        printf(", %c\n", items[i].lookahead);
    }
}

// Conflict check (simplified)
int checkConflict() {
    for(int i = 0; i < itemCount; i++) {
        for(int j = i + 1; j < itemCount; j++) {

            // Reduce-Reduce conflict
            if(items[i].dot == strlen(items[i].rhs) &&
               items[j].dot == strlen(items[j].rhs) &&
               items[i].lookahead == items[j].lookahead) {
                return 1;
            }

            // Shift-Reduce conflict
            if(items[i].dot < strlen(items[i].rhs) &&
               items[j].dot == strlen(items[j].rhs) &&
               items[i].lookahead == items[j].lookahead) {
                return 1;
            }
        }
    }
    return 0;
}

int main() {
    int n;
    char str[50];

    printf("Enter number of productions: ");
    scanf("%d", &n);

    printf("Enter productions (E->E+T format):\n");
    for(int i = 0; i < n; i++) {
        scanf("%s", str);
        addProduction(str);
    }

    // Initial item S' -> .S, $
    Item start;
    start.lhs = 'Z';  // augmented symbol
    strcpy(start.rhs, "S");
    start.dot = 0;
    start.lookahead = '$';

    addItem(start);

    // Compute closure
    closure();

    printf("\nLR(1) Items:\n");
    printItems();

    // Check CLR(1)
    if(checkConflict())
        printf("\nGrammar is NOT CLR(1)\n");
    else
        printf("\nGrammar satisfies CLR(1)\n");

    return 0;
}