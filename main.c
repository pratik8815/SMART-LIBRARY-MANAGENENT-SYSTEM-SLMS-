#include<stdio.h>
#include "library.h"
#include "file.h"
#include "student.h"

struct Library libraryManagement;

int main()
{
    libraryManagement.bookCount = 0;
    libraryManagement.studentCount = 0;

    loadDataFromFile(&libraryManagement);
    loadStudentFromFile(&libraryManagement);
    loadissuedFromFile(&libraryManagement);
   
    
    printf("\n=====================================================================\n");
    printf("|                                                                   |\n");
    printf("|                    W E L C O M E    T O   T H E                   |\n");
    printf("|                                                                   |\n");
    printf("|                📚  LIBRARY MANAGEMENT SYSTEM  📚                  | \n");
    printf("|                                                                   |\n");
    printf("|          Manage Books | Students | Issue & Return | Records       |\n");
    printf("|                                                                   |\n");
    printf("\n=====================================================================\n");
    int choice;
    do{
        
        printf("\n=====================================================================\n");
        printf("|                📚  LIBRARY MANAGEMENT SYSTEM  📚                  | \n");
        printf("=====================================================================\n");
        printf("| %-5s | %-40s | \n", "No.","Menu Options");
        printf("---------------------------------------------------------------------\n");
        printf("| %-5d | %-40s | \n", 1, "Book Management");
        printf("| %-5d | %-40s | \n", 2, "Student Management");
        printf("| %-5d | %-40s | \n", 3, "Issue / Return Books");
        printf("| %-5d | %-40s | \n", 4, "Search Books");
        printf("| %-5d | %-40s | \n", 5, "Exit & Save Data");
        printf("---------------------------------------------------------------------\n");
        printf("| 👉🏻 Please Enter your choise: ");
        scanf("%d",&choice);
        printf("\n=====================================================================\n");

        switch(choice)
        {
            case 1:
                bookManagement(&libraryManagement);
                break;
            case 2:
                studentManagement(&libraryManagement);
                break;
            case 3:
                issueReturn(&libraryManagement);
                break;
            case 4:
                searchBook(&libraryManagement);
                break;
            case 5:
                saveDataToFile(&libraryManagement);
                saveStudentToFile(&libraryManagement);
                break;
            default:
                printf("Invalid choice. Please try again...\n");        
        }
         
    } while (choice != 6);
       
     return 0;

    
}