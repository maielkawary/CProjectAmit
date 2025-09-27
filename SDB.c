#include <stdio.h>
#include <stdlib.h>

#include "STD.h"
#include "SDB.h"

uint8 studentNum = 3;

student database[10] =
{
    {1001, 2025, 1, 90, 2, 85, 3, 95},
    {1002, 2024, 4, 70, 5, 80, 6, 75},
    {1003, 2023, 7, 88, 8, 92, 9, 81}
};

/*
this function just compares the studentNum with STD_MAX ..
 student num is a gloabl var equals to number of students in the database
 STD_MAX is a macro equals to 10 "max number of students allowed"
*/

bool SDB_IsFull ()
{
    if(studentNum == STD_MAX)
    {
        printf("Database is full.\n");
        printf("-----------------------------------\n");
        return true;
    }else
    {
        printf("database not full you can add students!\n");
        printf("-----------------------------------\n");
        return false;
    }
}

/*
this function prints the students numbers which already saved in studentNum variable
*/

uint8 SDB_GetUsedSize()
{
    printf("Number of students = %u\n", studentNum);
    printf("-----------------------------------\n");
    return studentNum;
}

/*
this function allows the user to enter a now student to the database but with condition :
1- the id has to be from 1000 to 10000
2- the year hast to be from 2000 to 2025
3- the course number hast to be between 1 to 9
4- the course degree hast to be between 0 to 100
5- id must be not existed before in the database
it allows the user to enter all data first and then check on the data one by one
and through a msg to the user that describes the why the data was wrong exactly
and it add the new student data if none of the condtions has been broken
*/

bool SDB_AddEntry()
{
    bool idExist = false;
    if(!SDB_IsFull(false))
    {
        student temp;
        printf("\nEnter the Student ID : ");
        scanf("%u", &temp.Student_ID);
        printf("\nEnter the Student Year : ");
        scanf("%u", &temp.Student_year);
        printf("\nEnter the Student Course 1 : ");
        scanf("%u", &temp.Course1_ID);
        printf("\nEnter the Student Degree in Course 1: ");
        scanf("%u", &temp.Course1_grade);
        printf("\nEnter the Student Course 2 : ");
        scanf("%u", &temp.Course2_ID);
        printf("\nEnter the Student Degree in Course 2 : ");
        scanf("%u", &temp.Course2_grade);
        printf("\nEnter the Student Course 3 : ");
        scanf("%u", &temp.Course3_ID);
        printf("\nEnter the Student Degree in Course 3 : ");
        scanf("%u", &temp.Course3_grade);

        for (int i = 0; i<studentNum ; i++)
        {
            if(temp.Student_ID == database[i].Student_ID)
            {
                idExist = true;
                break;
            }
        }

        if(!(temp.Student_ID >= STD_ID_MIN && temp.Student_ID <= STD_ID_MAX) )
        {
            printf("\nYou Entered Invalid Id, try again id from %d to %d\n", STD_ID_MIN, STD_ID_MAX);
            printf("-----------------------------------\n");

            return false;
        }else if(!((temp.Course1_grade >= DEG_MIN && temp.Course1_grade <= DEG_MAX)
                &&(temp.Course2_grade >= DEG_MIN &&temp.Course2_grade <= DEG_MAX)
                &&(temp.Course3_grade >= DEG_MIN &&temp.Course3_grade <= DEG_MAX)))
        {
            printf("\nYou Entered Invalid Course degree, try again from %d to %d\n", DEG_MIN, DEG_MAX);
            printf("-----------------------------------\n");

            return false;
        }else if(!((temp.Course1_ID >= CRS_MIN && temp.Course1_ID <= CRS_MAX)
                &&(temp.Course2_ID >= CRS_MIN &&temp.Course2_ID <= CRS_MAX)
                &&(temp.Course3_ID >= CRS_MIN &&temp.Course3_ID <= CRS_MAX)))
        {
            printf("\nYou Entered Invalid Course ID, try again from %d to %d\n", CRS_MIN, CRS_MAX);
            printf("-----------------------------------\n");

            return false;
        }else if (!(temp.Student_year >= YEAR_MIN && temp.Student_year <= YEAR_MAX))
        {
            printf("\nYou Entered Invalid Course Year, try again from %d to %d\n", YEAR_MIN, YEAR_MAX);
            printf("-----------------------------------\n");

            return false;
        }else if (idExist)
        {
            printf("\nThe id you entered is already a student \n");
            printf("-----------------------------------\n");

            return false;
        }else
        {
            database[studentNum] = temp;
            studentNum ++;
            printf("\nYour Student has been added successfully !\n");
            printf("-----------------------------------\n");
            return true;
        }
    }else
    {
        printf("\nDatabase is already full\n ");
        printf("-----------------------------------\n");

        return false;
    }
}

/*
it takes an ID from the user and check if it's in the database
if yes then it delete the student from the database
and replace the that deleted element with the last element in the list
so that the list does not have a empty place in it and reduce the student number by one
and throws a successful msg
if no then it throws a msg that it we wans't able to find the id
*/

void SDB_DeletEntry(uint32 id)
{
    bool idExist = false;
    for(int i = 0; i<studentNum; i++)
    {
        if(database[i].Student_ID == id)
        {
            database[i] = database[studentNum-1];
            database[studentNum-1] = (student){0};
            studentNum --;
            idExist = true;
            printf("\nStudent %d is successfully deleted!\n", id);
            printf("-----------------------------------\n");
            break;
        }
    }
    if(!idExist)
    {
        printf("\nStudent can't be found !!\n");
        printf("-----------------------------------\n");
    }
}

/*
in this function the user passes an Id and it prints the student info
if the id not existed it throw a msg that says "the id not existed"
*/

bool SDB_ReadEntry(uint32 id)
{
    for(int i = 0; i<studentNum; i++)
    {
        if(database[i].Student_ID == id)
        {
            printf("Student Id : %u\n"
                   "Student Year : %u\n"
                   "Student Course 1 : %u\n"
                   "Student Course 1 degree : %u\n"
                   "Student Course 2 : %u\n"
                   "Student Course 2 degree : %u\n"
                   "Student Course 3 : %u\n"
                   "Student Course 3 degree : %u\n"
                   "------------------------------------\n"
                   , database[i].Student_ID, database[i].Student_year, database[i].Course1_ID, database[i].Course1_grade,
                   database[i].Course2_ID, database[i].Course2_grade, database[i].Course3_ID, database[i].Course3_grade);
            return true;
        }
    }

    printf("The Id you Entered does not exist\n");
    printf("-----------------------------------\n");
    return false;
}

/*
in the function we pass a variable by reference "count" and then we assign it to studentNum
and also we pass an array by reference called list it's size is 10
we assign the values of IDs from the database to the list array and then print it
and also print the student numbers
*/

void SDB_GetList(uint8* count, uint32* list)
{
    *count = studentNum;
    for (int i = 0; i< *count; i++)
    {
        list[i] = database[i].Student_ID;
    }

    printf("Number of students: %u\n", *count);

    for (int i = 0; i< *count; i++)
    {
        printf("Student ID [%d] = %u\n", i, list[i]);
    }
    printf("-----------------------------------\n");
}

/*
it this function we take an Id from the user and check if it does exist in the database
if yes we throw a msg "yes it does exist"
if no "it doesn't exist"
*/

bool SDB_IsIdExist (uint32 id)
{
    for(int i = 0; i<studentNum; i++)
    {
        if(database[i].Student_ID == id)
        {
            printf("Yes the ID you entered Exist in the Database.\n");
            printf("-----------------------------------\n");
            return true;
        }
    }

    printf("The Id you Entered does not exist\n");
    printf("-----------------------------------\n");
    return false;
}

