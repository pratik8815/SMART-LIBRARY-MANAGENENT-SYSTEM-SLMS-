#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "library.h"
#include "student.h"
#include "file.h"
#include "issue.h"
#include <time.h>

void issueReturn(struct Library *lib)
{
    int opt;
    printf("\n============================================================\n");
    printf("|                      Issue / Return Book                 |\n");
    printf("============================================================\n");
    printf("| %-3s | %-30s |\n", "No", "Options");
    printf("------------------------------------------------------------\n");
    printf("| %-3d | %-30s |\n", 1, "Issue Book");
    printf("| %-3d | %-30s |\n", 2, "Return Book From Student");
    printf("| %-3d | %-30s |\n", 3, "View Current Borrowed Books");
    printf("| %-3d | %-30s |\n", 4, "Return to Main Menu");
    printf("============================================================\n");
    printf("Select one option:-> ");
    scanf("%d", &opt);
    printf("============================================================\n");
    getchar();


    switch(opt)
    {
        case 1:
        issueBook(lib);
        break;

        case 2:
        returnBook(lib);
        break;

        case 3:
        viewissueBook(lib);
        break;

        case 4:
        return;

        default:
        printf("Invalid Input...Try Again\n");
    }    
}

void issueBook(struct Library *lib)
{
    int id,prn;
    printf("\n======================================= ALL BOOKS ===============================\n");
    printf("%-10s %-30s %-25s %-10s\n", "ID", "TITLE", "AUTHOR", "QUANTITY");
    printf("---------------------------------------------------------------------------------\n");
    for(int i = 0; i < lib->bookCount; i++)
    {
                
        printf("%-10d %-30s %-25s %-10d\n",lib->books[i].id,lib->books[i].title,lib->books[i].author,lib->books[i].quantity);
    }
    printf("\n=================================================================================\n");

    printf("Enter ID of Book:->");
    scanf("%d",&id);

    printf("Enter Your PRN / Roll No:->");
    scanf("%d",&prn);

    // student student
    int index1 = -1;
    for(int i = 0; i < lib->studentCount; i++)
    {
        if(lib->students[i].roll == prn)
        {
            index1 = i;
            break;
        }
    }
    if(index1 == -1)
    {
        printf("⚠️ Student Not Found ⚠️\n");
        return;
    }
    // book search
    int index2= -1;
    for(int i = 0; i < lib->bookCount;i++)
    {
        if(lib->books[i].id == id)
        {
            index2 = i;
            break;
        }
    }
    if(index2 == -1)
    {
        printf("⚠️ Book Not Found ⚠️\n");
        return;        
    }

    if(lib->books[index1].quantity <= 0)
    {
        printf("❌ Book Not Available ❌\n");
        return;
    }
    // issue Book
    lib->issues[lib->issueCount].roll = prn;
    lib->issues[lib->issueCount].bookId = id;
    strcpy(lib->issues[lib->issueCount].name,lib->students[index1].name);

    time_t t = time(NULL);

    struct tm tm = *localtime(&t);

    sprintf(lib->issues[lib->issueCount].issueDate,"%02d-%02d-%04d",tm.tm_mday,tm.tm_mon + 1,tm.tm_year + 1900);


    lib->issueCount++;
    lib->books[index2].quantity--;
    printf("✅ Book Issued Successfully ✅\n");

    saveOneIssuedRecord(&lib->issues[lib->issueCount -1]);
    saveDataToFile(lib);

}
void returnBook(struct Library *lib)
{

    printf("\n================================== ISSUED BOOK'S RECORD =================================\n");
    printf("%-10s %-30s %-25s %-10s\n", "ROLL NO", "ID", "NAME", "ISSUE DATE");
    printf("---------------------------------------------------------------------------------\n");
    for(int i = 0; i < lib->issueCount; i++)
    {
                
        printf("%-10d %-30d %-25s %-10s\n",lib->issues[i].roll,lib->issues[i].bookId,lib->issues[i].name,lib->issues[i].issueDate);
    }
    printf("\n=================================================================================\n");


    int rs,bookid;
    int findex = -1;
    printf("Enter Roll No:");
    scanf("%d",&rs);
    printf("Enter the Book ID:");
    scanf("%d",&bookid);

    for(int i = 0; i < lib->issueCount;i++)
    {
        if(lib->issues[i].roll==rs && lib->issues[i].bookId == bookid)
        {
            findex = i;
            break;
        }
    }
    if(findex == -1)
    {
        printf("\n⚠️ No Book Issued For These Student ⚠️\n");
        return;
    }

    // delete record by left shift
    for(int i = findex; i < lib->issueCount -1;i++)
    {
        lib->issues[i] = lib->issues[i+1];
    }
    lib->issueCount--;

    // to add book back to the library
    for(int i = 0; i < lib->bookCount;i++)
    {
        if(lib->books[i].id == bookid)
        {
            lib->books[i].quantity++;
            break;
        }
    }
    saveAllIssuedToFile(lib);
    saveDataToFile(lib);
    printf("\n✅ Book Returned Successfullly ✅\n");


    
    
}
void viewissueBook(struct Library *lib)
{
    printf("\n================================== ISSUED BOOK'S RECORD =================================\n");
    printf("%-10s %-30s %-25s %-10s\n", "ROLL NO", "ID", "NAME", "ISSUE DATE");
    printf("---------------------------------------------------------------------------------\n");
    for(int i = 0; i < lib->issueCount; i++)
    {
                
        printf("%-10d %-30d %-25s %-10s\n",lib->issues[i].roll,lib->issues[i].bookId,lib->issues[i].name,lib->issues[i].issueDate);
    }
    printf("\n=================================================================================\n");

}