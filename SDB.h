#ifndef SDB_H
#define SDB_H

#include "STD.h"

#ifndef STD_MAX
#define STD_MAX 10
#endif

#ifndef CRS_MAX
#define CRS_MAX 9
#endif

#ifndef CRS_MIN
#define CRS_MIN 1
#endif

#ifndef DEG_MAX
#define DEG_MAX 100
#endif

#ifndef DEG_MIN
#define DEG_MIN 0
#endif

#ifndef STD_ID_MAX
#define STD_ID_MAX 10000
#endif

#ifndef STD_ID_MIN
#define STD_ID_MIN 1000
#endif

#ifndef YEAR_MAX
#define YEAR_MAX 2025
#endif

#ifndef YEAR_MIN
#define YEAR_MIN 2000
#endif

typedef struct SimpleDb
{
uint32 Student_ID;
uint32 Student_year;
uint32 Course1_ID;
uint32 Course1_grade;
uint32 Course2_ID;
uint32 Course2_grade;
uint32 Course3_ID;
uint32 Course3_grade;
} student;

extern student database[STD_MAX];
extern uint8 studentNum;

bool SDB_IsFull ();
uint8 SDB_GetUsedSize();
bool SDB_AddEntry();
void SDB_DeletEntry(uint32 id);
bool SDB_ReadEntry(uint32 id);
void SDB_GetList(uint8* count, uint32* list);
bool SDB_IsIdExist (uint32 id);

void SDB_APP();
void SDB_action (uint8 choice);


#endif // SDB_H
