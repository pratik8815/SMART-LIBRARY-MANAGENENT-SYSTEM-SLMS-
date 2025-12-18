#include<stdio.h>
#include<string.h>
#include "library.h"
#include "file.h"
#include "student.h"

void saveDataToFile(struct Library *lib)
{
    FILE * my_file = fopen("library.csv", "w");
    if(my_file == NULL)
    {
        return;
    }
    for(int i = 0; i < lib->bookCount;i++)
    {
        fprintf(my_file," %d,%s,%s,%d\n",lib->books[i].id,lib->books[i].title,lib->books[i].author,lib->books[i].quantity);
    }
    fclose(my_file);
}

void loadDataFromFile(struct Library *lib)
{
    FILE * my_file = fopen("library.csv","r");
    if(my_file == NULL)
    {
        return;
    }
    lib->bookCount = 0;
   while (fscanf(my_file," %d,%49[^,],%49[^,],%d\n",&lib->books[lib->bookCount].id,lib->books[lib->bookCount].title,lib->books[lib->bookCount].author,&lib->books[lib->bookCount].quantity) == 4)
    {
        lib->bookCount++;
    }
    fclose(my_file);
}

void saveStudentToFile(struct Library *lib)
{
    FILE * fp = fopen("student.csv", "w");
    if(fp == NULL)
    {
        return;
    }
    
    int i = lib->studentCount - 1;

    for(int i = 0;i < lib-> studentCount;i++)
    {
        fprintf(fp, "%d,%s,%s,%s\n",lib->students[i].roll,lib->students[i].name,lib->students[i].email,lib->students[i].phone);
    }
    fclose(fp);
}

void loadStudentFromFile(struct Library *lib)
{
    FILE * fp = fopen("student.csv","r");
    if(fp == NULL)
    {
        return;
    }
    lib->studentCount = 0;
    while (fscanf(fp,"%d,%49[^,],%49[^,],%14[^\n]",&lib->students[lib->studentCount].roll,lib->students[lib->studentCount].name,lib->students[lib->studentCount].email,lib->students[lib->studentCount].phone) == 4)
    {
        lib->studentCount++;
    }
    fclose(fp);
}

void saveOneIssuedRecord(struct Issue *i)
{
    FILE *issue_file = fopen("issue.csv","a");  // append NEW record
    if(issue_file == NULL)
        return;

    fprintf(issue_file,"%d,%d,%s,%s\n",
            i->roll,
            i->bookId,
            i->name,
            i->issueDate);

    fclose(issue_file);
}

void saveAllIssuedToFile(struct Library *lib)
{
    FILE *fp = fopen("issue.csv", "w");  // overwrite full file
    if (fp == NULL)
        return;

    for(int i = 0; i < lib->issueCount; i++)
    {
        fprintf(fp, "%d,%d,%s,%s\n",
                lib->issues[i].roll,
                lib->issues[i].bookId,
                lib->issues[i].name,
                lib->issues[i].issueDate);
    }

    fclose(fp);
}

void loadissuedFromFile(struct Library *lib)
{
    FILE *issu_file = fopen("issue.csv", "r");
    if(issu_file == NULL)
    return;

    lib->issueCount = 0;
    while(fscanf(issu_file,"%d,%d,%49[^,],%14[^\n]\n",&lib->issues[lib->issueCount].roll,&lib->issues[lib->issueCount].bookId,lib->issues[lib->issueCount].name,lib->issues[lib->issueCount].issueDate) == 4)
    {
        lib->issueCount++;
    }
    fclose(issu_file);
}
