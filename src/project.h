#ifndef _PROJECT__H_
#define _PROJECT__H_
#endif //! _PROJECT__H_
#include <stdio.h>
/*  struct nation to store the data
*   each nation is a node of a linked list
*   each node has:
*   -   name 
*   -   gold medal
*   -   silver medal
*   -   bronze medal
*   -   "next" field pointing to the next node of the list
*/
typedef struct nation {
    char name[1000];
    int gold;
    int silver;
    int bronze;
    struct nation* next;
} Nation;

int addNation(Nation*, char* name);
int addMedals(Nation* start, char* name, int i_gold, int i_silver, int i_bronze);
int sortAndPrint(Nation* start, FILE* stream);
int compareNations(const void* aa, const void* bb);
int loadFromFile(Nation* start, FILE* source);
void freeAll(Nation*);
