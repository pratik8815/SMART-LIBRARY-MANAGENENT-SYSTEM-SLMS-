#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "library.h"
#include "file.h"


void bookManagement(struct Library *lib)
{
    int choice;
    int id;
    char title[50];
    char author[50];
    int quantity;


    printf("\n=====================================================================\n");
    printf("|                           BOOK MANAGEMENT                         | \n");
    printf("=====================================================================\n");
    printf("| %-5s | %-40s | \n", "No.","Options");
    printf("---------------------------------------------------------------------\n");
    printf("| %-5d | %-40s | \n", 1, "Add New Book");
    printf("| %-5d | %-40s | \n", 2, "View All Books");
    printf("| %-5d | %-40s | \n", 3, "Find Book by Title / Author / ID");
    printf("| %-5d | %-40s | \n", 4, "Update Book Details");
    printf("| %-5d | %-40s | \n", 5, "Delete Book");
    printf("| %-5d | %-40s | \n", 6, "Back to Main Menu");
    printf("---------------------------------------------------------------------\n");
    printf("| Please Enter your choise: ");
    scanf("%d",&choice);
    printf("\n=====================================================================\n");
    
    switch (choice)
    {
        ///////////////// to add book
        case 1:
        printf("==== Enter Detils ====\n");
        printf("Enter Book id: ");
        scanf("%d",&id);
        
        getchar(); // to clear buffer

        for(int i = 0; i < lib->bookCount;i++)             // to check the book is already exist or not
        {
            if(lib->books[i].id == id)             
            {
                printf("\n ⚠️ Book already exists ⚠️ \n");
                return;
            }
        }
        lib->books[lib->bookCount].id = id;   // to store
         
        printf("Enter Book Title: ");
        fgets(lib->books[lib->bookCount].title, 50,stdin);
        lib->books[lib->bookCount].title[strcspn(lib->books[lib->bookCount].title, "\n")] = '\0';
        
        
        printf("Enter Author Name: ");
        fgets(lib->books[lib->bookCount].author, 50,stdin);
        lib->books[lib->bookCount].author[strcspn(lib->books[lib->bookCount].author, "\n")] = '\0';
        

        printf("Enter Quantity: ");
        scanf("%d",&lib->books[lib->bookCount].quantity);
        
        lib->bookCount++;

        saveDataToFile(lib);
        loadStudentFromFile(lib);

        printf("\n Book added successfully...\n");
        break;


        
       ////////////// to view book

        case 2:
        
        if(lib->bookCount == 0)
        {
            printf("\nNo books avaliable in library...\n");
        }
        else{
            printf("\n======================================= ALL BOOKS ===============================\n");
            printf("%-10s %-30s %-25s %-10s\n", "ID", "TITLE", "AUTHOR", "QUANTITY");
            printf("---------------------------------------------------------------------------------\n");
            for(int i = 0; i < lib->bookCount; i++)
            {
                
                printf("%-10d %-30s %-25s %-10d\n",lib->books[i].id,lib->books[i].title,lib->books[i].author,lib->books[i].quantity);
            }
            printf("\n=================================================================================\n");
        }
        saveDataToFile(lib);
        break;


        //////////////// to search book
        case 3:

        {
            int choice;
            printf("=============================\n");
            printf("---- Select Your Option ----\n");
            printf("=============================\n");
            printf("1. Search by Id\n2. Search by Title\n3. Search by Author\n");
            printf("Enter the Option: ");
            scanf("%d",&choice);


            getchar();  // clear buffer

            int found = 0;
            switch (choice)
            {
                case 1:                      //search by ID
                printf("Enter Id: ");
                scanf("%d",&id);

                found = 0;

                for(int i = 0; i < lib->bookCount;i++)
                {
                    if(lib->books[i].id == id)
                    {
                        printf("\n-------- Book Found --------\n");
                        printf("Book ID  :-    %d\n",lib->books[i].id);
                        printf("Title    :-    %s\n",lib->books[i].title);
                        printf("Author   :-    %s\n",lib->books[i].author);
                        printf("Quantity :-    %d\n",lib->books[i].quantity);
                        found = 1;
                        break;
                    }  
                }
                if (!found)
                {
                    printf("\n❌ Book not found\n");
                }
                //return -1;
                break;

                case 2:                     // search by title
                printf("Enter Title: ");
                scanf(" %[^\n]",title);

                found = 0;
                for(int i = 0; i < lib->bookCount;i++)
                {
                    if(strcmp(lib->books[i].title,title) == 0)
                    {
                        printf("\n-------- Book Found --------\n");
                        printf("Book ID  :-    %d\n",lib->books[i].id);
                        printf("Title    :-    %s\n",lib->books[i].title);
                        printf("Author   :-    %s\n",lib->books[i].author);
                        printf("Quantity :-    %d\n",lib->books[i].quantity);
                        found = 1;
                        break;            
                    }                    
                }
                if(!found)
                {
                    printf("\n❌ Book not found\n");
                }
                break;

                case 3:                      // search by author
                printf("Enter Author: ");
                scanf(" %[^\n]",author);

                found = 0;
                for(int i = 0; i < lib->bookCount;i++)
                {
                    if(strcmp(lib->books[i].author,author) == 0)
                    {
                        printf("\n-------- Book Found --------\n");
                        printf("Book ID  :-    %d\n",lib->books[i].id);
                        printf("Title    :-    %s\n",lib->books[i].title);
                        printf("Author   :-    %s\n",lib->books[i].author);
                        printf("Quantity :-    %d\n",lib->books[i].quantity);
                        found = 1;
                        break;
                    
                    }                    
                }
                if(!found)
                {
                    printf("\n❌ Book not found\n");
                }
                break;
            }
            
            break;
        }


        ////////////////// to Update Book Details
        case 4:
            {
                int opt;
                char input[50];
                printf("Enter the Id of book which you want to edit\n");
                printf("Enter Id: ");
                scanf("%d",&id);

                int found = -1;                     //Assume book not found                  
                for(int i = 0; i < lib->bookCount;i++)    // to find book in whole  
                {
                    if(lib->books[i].id == id)
                    {
                        found = i;                   //Store the index of the found book
                        break;
                    }
                }

                if(found == -1)                      //Book does not exist
                {
                    printf("⚠️   Book not Found   ⚠️\n");
                    break;
                }
                printf("\n-------- Current Book Details --------\n");
                printf("Book ID  :-    %d\n",lib->books[found].id);
                printf("Title    :-    %s\n",lib->books[found].title);
                printf("Author   :-    %s\n",lib->books[found].author);
                printf("Quantity :-    %d\n",lib->books[found].quantity);

                

                printf("\n============================ Enter New Details ============================\n");
                printf("1. Edit New Title Name\n2. Edit New Author Name\n3. Enter Quantity\n");
                printf("=============================\n");
                printf("---- Select your Choice ----\n");
                printf("=============================\n");
                scanf("%d",&opt);
                getchar();                        // clear newline only once after reading opt

                switch (opt)
                {
                    
                    case 1:
                    {
                        printf("New Title: ");
                        //getchar();    // clear leftover newline (use only if while using scanf) 

                        fgets(input, sizeof(input), stdin);
                        input[strcspn(input, "\n")] = '\0';

                        if (strlen(input) > 0)                           // check if usr pressed only ENTER without typing anything
                        {
                            strcpy(lib->books[found].title, input);
                            printf("Title updated Successfully...✅\n");
                        }
                        else
                        {
                            printf("⚠️   Invalid Title   ⚠️\n");
                        }
                    }
                    break;
                    case 2:
                    {
                        printf("New Author: ");
                        //getchar();  // clear leftover newline

                        fgets(input, sizeof(input), stdin);
                        input[strcspn(input, "\n")] = '\0';

                        if (strlen(input) > 0)                 // check if usr pressed only ENTER without typing anything
                        {
                            strcpy(lib->books[found].author, input);
                            printf("Author Name Updated Successfully...✅\n");
                        }
                        else{
                            printf("⚠️   Invalid Author Name   ⚠️\n");
                        }
                    }
                    break;
                    case 3:
                    {
                        int qut;
                        printf("New Quantity: ");
                        scanf("%d",&qut);

                        if(qut >= 0)
                        {
                            lib->books[found].quantity = qut;
                            printf("Quantity updated Successfully...✅\n");
                        }
                        else{
                            printf("⚠️  Invalid Quantity   ⚠️\n");     // if user enter -ve number
                        }
                    }
                    break;

                    printf("\n Book Updated Successfully..\n");
                    printf("\n=============================\n");
                }  
                saveDataToFile(lib);  
                break;   
            }

        case 5:   // to delete book
        {
            printf("\n======================================= ALL BOOKS ===============================\n");
            printf("%-10s %-30s %-25s %-10s\n", "ID", "TITLE", "AUTHOR", "QUANTITY");
            printf("---------------------------------------------------------------------------------\n");
            for(int i = 0; i < lib->bookCount; i++)
            {
                
                printf("%-10d %-30s %-25s %-10d\n",lib->books[i].id,lib->books[i].title,lib->books[i].author,lib->books[i].quantity);
            }
            printf("\n=================================================================================\n");

            char repeat;
            do
            {
                int foundindex = -1;
                            
                printf("Enter Id: ");
                scanf("%d",&id);

                for(int i = 0; i < lib->bookCount;i++)     // To find book by ID
                {
                    if(lib->books[i].id == id)
                    {
                        foundindex = i;
                        printf("\n-------- Book Found --------\n");
                        printf("Book ID  :-    %d\n",lib->books[i].id);
                        printf("Title    :-    %s\n",lib->books[i].title);
                        printf("Author   :-    %s\n",lib->books[i].author);
                        printf("Quantity :-    %d\n",lib->books[i].quantity);                       
                        break;
                        
                    }  
                }
                if(foundindex == -1)
                {
                    printf("\n❌ Book Not Found ❌\n");
                }
                else
                {
                    int choice;
                    printf("\nPress 0 for Delete\nPress 1 Keep This Book\n");
                    printf("Enter Your Choice:");
                    scanf("%d",&choice);

                    if(choice == 0)
                    {
                        for(int i = foundindex; i < lib->bookCount -1;i++)
                        {
                            lib->books[i] = lib->books[i + 1];
                        }
                        lib->bookCount--;
                        saveDataToFile(lib);
                        printf("\n----- Book Deleted -----\n");
                    }
                    else{
                        printf("\n----- Book Not Deleted -----\n");
                    }   
                }
                printf("\n----- You Want to Deleted Another Book?? -----\n");
                printf("\nFor YES Press 'Y'\nFor NO Press 'N'\n");
                scanf(" %c", &repeat);
        }while(repeat == 'Y' || repeat == 'y');            
    }
    break;
}  
}

void searchBook(struct Library *lib)
{
        int choice;
        int id;
        char title[50];
        char author[50];
        int quantity;
            printf("=============================\n");
            printf("---- Select Your Option ----\n");
            printf("=============================\n");
            printf("1. Search by Id\n2. Search by Title\n3. Search by Author\n");
            printf("Enter the Option: ");
            scanf("%d",&choice);


            getchar();  // clear buffer

            int found = 0;
            switch (choice)
            {
                case 1:                      //search by ID
                printf("Enter Id: ");
                scanf("%d",&id);

                found = 0;

                for(int i = 0; i < lib->bookCount;i++)
                {
                    if(lib->books[i].id == id)
                    {
                        printf("\n-------- Book Found --------\n");
                        printf("Book ID  :-    %d\n",lib->books[i].id);
                        printf("Title    :-    %s\n",lib->books[i].title);
                        printf("Author   :-    %s\n",lib->books[i].author);
                        printf("Quantity :-    %d\n",lib->books[i].quantity);
                        found = 1;
                        break;
                    }  
                }
                if (!found)
                {
                    printf("\n❌ Book not found\n");
                }
                //return -1;
                break;

                case 2:                     // search by title
                printf("Enter Title: ");
                scanf(" %[^\n]",title);

                found = 0;
                for(int i = 0; i < lib->bookCount;i++)
                {
                    if(strcmp(lib->books[i].title,title) == 0)
                    {
                        printf("\n-------- Book Found --------\n");
                        printf("Book ID  :-    %d\n",lib->books[i].id);
                        printf("Title    :-    %s\n",lib->books[i].title);
                        printf("Author   :-    %s\n",lib->books[i].author);
                        printf("Quantity :-    %d\n",lib->books[i].quantity);
                        found = 1;
                        break;            
                    }                    
                }
                if(!found)
                {
                    printf("\n❌ Book not found\n");
                }
                break;

                case 3:                      // search by author
                printf("Enter Author: ");
                scanf(" %[^\n]",author);

                found = 0;
                for(int i = 0; i < lib->bookCount;i++)
                {
                    if(strcmp(lib->books[i].author,author) == 0)
                    {
                        printf("\n-------- Book Found --------\n");
                        printf("Book ID  :-    %d\n",lib->books[i].id);
                        printf("Title    :-    %s\n",lib->books[i].title);
                        printf("Author   :-    %s\n",lib->books[i].author);
                        printf("Quantity :-    %d\n",lib->books[i].quantity);
                        found = 1;
                        break;
                    
                    }                    
                }
                if(!found)
                { 
                    printf("\n❌ Book not found\n");
                }
                break;
            }
        
    // Search book by Title / Author / ID
}
void exitProgram(struct Library *lib)
{
    saveDataToFile(lib); 
    // Save data before exit
}
