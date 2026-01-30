#include "project.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// data is stored as a linked list of struct Nation

                           

int main(void) {
    // start node of the linked list
    Nation start = {"", 0, 0, 0};  
    int on = 1;
    while(on) {
        char line[1000];    // buffer to hold each command line
        char command;       // first character to hold command

        fgets(line, 1000, stdin);   // get from input to buffer
        sscanf(line, "%c", &command);   // assign command from buffer to command holder

        // cases of command
        if (command == 'A') {
            char name[1000];    // buffer to hold name
            int ret = sscanf(line, "%c %s", &command, name); // assign name
            if (ret != 2) {     // if not enough arguments
                printf("Not correct arguments\n");
            } else {
                int res = addNation(&start, name);
                if (res) {
                    printf("Nation \"%s\" is already in the database.\n", name);
                } else {
                printf("SUCCESS\n");
                }
            }
        } else if (command == 'M') {
            char name[1000];    // buffer to hold name
            int gold;
            int silver;
            int bronze;
            int ret = sscanf(line, "%c %s %d %d %d", &command, name, &gold, &silver, &bronze);  // assign arguments
            if (ret != 5) {     // if not enough arguments
                printf("Not correct arguments\n");
            } else {
                int res = addMedals(&start, name, gold, silver, bronze);
                if (res) {
                    printf("Nation \"%s\" is not in the database.\n", name);
                } else {
                    printf("SUCCESS\n");
                }
            }
        } else if (command == 'L') {
            sortAndPrint(&start, stdout);
            printf("SUCCESS\n");
        } else if (command == 'W') {
            char name[1000];
            int ret = sscanf(line, "%c %s", &command, name);
            if (ret != 2) {
                printf("Incorrect arguments\n");
            } else {
                FILE* f = fopen(name, "w");
                if (!f) {
                    printf("An error has occured\n");
                } else if (sortAndPrint(&start, f)) {
                    printf("An error has occured\n");
                    fclose(f);
                } else {
                    printf("SUCCESS\n");
                    fclose(f);
                }
            }
        } else if (command == 'O') {
            char name[1000];
            int ret = sscanf(line, "%c %s", &command, name);
            if (ret != 2) {
                printf("Incorrect arguments\n");
            } else {
                FILE* f = fopen(name, "r");
                if (!f) {
                    printf("Cannot open file %s for reading.\n", name);
                } else {
                    int res = loadFromFile(&start, f);
                    if (res) {
                        printf("An error has occured\n");
                        fclose(f);
                    } else {
                        printf("SUCCESS\n");
                        fclose(f);
                    }
                }
            }
        } else if (command == 'Q') {
            freeAll(&start);
            on = 0;
            printf("SUCCESS\n");
        } else {
            printf("Invalid command \n");
        }
    }
    return 0;
}

/*  function to add new nation
*   -   returns 1 if new nation already existed
*   -   returns 0 if the new nation is added
*/
int addNation(Nation* start, char* name) {
    Nation* x = start;         //
    // check if the nation already existed, and get the last node
    while (x->next != NULL) {
        if (!strcmp(x->name, name)) {
            return 1;
        }
        x = x->next;
    }
    if (!strcmp(x->name, name)) {   // check if the last node has the specified name
        return 1;
    }

    // creates a new nation node
    Nation* new = (Nation*) malloc(sizeof(Nation));
    strcpy(new->name, name);
    new->gold = 0;
    new->silver = 0;
    new->bronze = 0;
    new->next = NULL;
    // adds the new nation to the end of the linked list
    x->next = new;
    return 0;
}

/*  function to add medals
*   -   returns 1 if not successful
*   -   returns 0 if successful
*/
int addMedals(Nation* start, char* name, int i_gold, int i_silver, int i_bronze) {
    Nation* x = start;
    // get the node with the specified name, excluding the last node
    while (x->next != NULL) {
        if (!strcmp(x->name, name)) {
            break;
        }
        x = x->next;
    }
    if (strcmp(x->name, name)) {   // check the last node has the specified name
        return 1;   // if not return error
    }

    // add medals
    x->gold += i_gold;
    if(x->gold < 0) {
        x->gold = 0;
    }
    x->silver += i_silver;
    if(x->silver < 0) {
        x->silver = 0;
    }
    x->bronze += i_bronze;
    if(x->bronze < 0) {
        x->bronze = 0;
    }
    return 0;
}

/*  function to sort nations based on gold medals
*   prints the sorted order into given stream
*   -   returns 1 if an error occurs
*   -   returns 0 if successful
*   this function creates a dynamically allocated array of pointers to each nation node
*   sorts with array with qsort
*   prints the list to the given stream
*/
int sortAndPrint(Nation* start, FILE* stream) {
    Nation* x = start;
    // get the number of nations in the database excluding the first node
    int i = 0;  
    while (x->next != NULL) {
        i++;
        x = x->next;
        
    }
    if (!i) {   // if no nation has been added yet, print nothing and return
        return 0;
    }

    x = start->next;    // reset to the first nation 
    // create an array of pointer to nations
    Nation** array = (Nation**) malloc(i * sizeof(Nation*));   
    for (int j = 0; j < i; j++) {   // add nations to the array
        array[j] = x;
        x = x->next;
    }

    qsort(array, i, sizeof(Nation*), compareNations);   // sort with compareNations
    
    for (int j = 0; j < i; j++) {   // print each nation into the give sream
        fprintf(stream, "%s %d %d %d\n", array[j]->name, array[j]->gold, array[j]->silver, array[j]->bronze);
    }
    if (ferror(stream)) {   // if there is an error with sream, returns 1
        free(array);    // free the array
        return 1;
    }

    free(array);    // free the array
    return 0;
}
/*  helper function for qsort in sortAndPrint function */
int compareNations(const void* aa, const void* bb) {
    const Nation* const *a = aa;
    const Nation* const *b = bb;
    if ((*a)->gold > (*b)->gold) {
        return -1;
    } else if ((*a)->gold < (*b)->gold) {
        return 1;
    } else {
        if ((*a)->silver > (*b)->silver){
            return -1;
        } else if ((*a)->silver < (*b)->silver) {
            return 1;
        } else {
            if ((*a)->bronze > (*b)->bronze){
                return -1;
            } else if ((*a)->bronze < (*b)->bronze) {
                return 1;
            } else {
                return 0;
            }
        }
    }
}

int loadFromFile(Nation* start, FILE* source) {
    // free all existing nodes in the database except the start node
    freeAll(start);
    char line[1000];
    char* x = fgets(line, 1000, source);
    while(x) {
        
        char i_name[1000];
        int i_gold;
        int i_silver;
        int i_bronze;
        sscanf(line, "%s %d %d %d", i_name, &i_gold, &i_silver, &i_bronze);
        
        addNation(start, i_name);
        addMedals(start, i_name, i_gold, i_silver, i_bronze);
        x = fgets(line, 1000, source);
    }
    return 0;
}
/*  function free all memory in the database */
void freeAll(Nation* start) {
    Nation* x = start;         
    while (x->next != NULL) {
        Nation* y = x->next;
        Nation* z = y->next;
        free(y);
        x->next = z;
    }
}
// TODO:: implement your project here!