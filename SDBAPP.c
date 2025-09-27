#include <stdio.h>
#include <stdlib.h>

#include "STD.h"
#include "SDB.h"

typedef enum {
    exitProg, addEntry, getSize, readData,
    getListIDs, isIDExist, deletData, isDatabaseFull, toEnterFunc
} progOption ;

/*
I created an enum that has 8 values where 0 means to exit the program
and I do a super loop that breaks only if the user entered exitProg which = 0
and it is calling another function called SDB_action

*/

void SDB_APP()
{
    progOption option = toEnterFunc;
    uint8 userOption;
    while(option)
    {
        printf("1. To add entry, enter 1\n"
            "2. To get used size in database, enter 2\n"
            "3. To read student data, enter 3\n"
            "4. To get the list of all student IDs, enter 4\n"
            "5. To check is ID is existed, enter 5\n"
            "6. To delete student data, enter 6\n"
            "7. To check is database is full, enter 7\n"
            "8. To exit enter 0\n");
        scanf("%d", &userOption);

        SDB_action(userOption);
        option = userOption;

    }
}

/*
it switches on the user choice and call a suitable function it do the handle
if the user entered another number other than from 0 to 7
    then it throws a msg that says "enter a number from 0 to 7"
*/

void SDB_action (uint8 choice)
{
    uint32 id;
    uint32 list[10];
    uint8  count;
    switch(choice)
    {
        case addEntry:
            SDB_AddEntry();
            break;
        case getSize:
            SDB_GetUsedSize();
            break;
        case readData:
            printf("Enter the student ID you want to read : ");
            scanf("%u", &id);
            SDB_ReadEntry(id);
            break;
        case getListIDs:
            SDB_GetList(&count, list);
            break;
        case isIDExist:
            printf("Enter the student ID you want to check : ");
            scanf("%u", &id);
            SDB_IsIdExist(id);
            break;
        case deletData:
            printf("Enter the student ID you want to delete : ");
            scanf("%u", &id);
            SDB_DeletEntry(id);
            break;
        case isDatabaseFull:
            SDB_IsFull();
            break;
        case exitProg:
            break;
        default:
            printf("enter only number from 0 to 7\n");
            break;
    }

}

