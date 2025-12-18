#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "library.h"
#include "student.h"
#include "file.h"


void studentManagement(struct Library *lib)
{

    int opt;
    printf("\n============================================================\n");
    printf("|                   STUDENT MANAGEMENT                    |\n");
    printf("============================================================\n");
    printf("| %-3s | %-30s |\n", "No", "Options");
    printf("------------------------------------------------------------\n");
    printf("| %-3d | %-30s |\n", 1, "Register New Student");
    printf("| %-3d | %-30s |\n", 2, "Remove Student Record");
    printf("| %-3d | %-30s |\n", 3, "Display All Students");
    printf("| %-3d | %-30s |\n", 4, "Return to Main Menu");
    printf("============================================================\n");
    printf("Select one option:-> ");
    scanf("%d", &opt);
    printf("============================================================\n");
    getchar();

    switch (opt)
    {
        case 1:
        addStudent(lib);
        break;

        case 2:
        deleteStudent(lib);
        break;

        case 3:
        viewStudents(lib);
        break;

       
        case 4:
        return;

        default:
        printf("Invalid Input...Try Again\n");
    }

}
void addStudent(struct Library *lib)
{    
            int i = lib->studentCount;  // append at END

            printf("==== Enter Student Details ====\n");

            // --------- ROLL NUMBER ----------
            printf("Enter Roll No: ");
            scanf("%d", &lib->students[i].roll);
            getchar();

            // Check duplicate roll
            for (int j = 0; j < lib->studentCount; j++)
            {
                if (lib->students[j].roll == lib->students[i].roll)
                {
                    printf("❌ Roll number already exists ❌\n");
                    return;
                }
            }

            // --------- NAME ----------
            printf("Enter Name: ");
            fgets(lib->students[lib->studentCount].name, 50, stdin);
            lib->students[lib->studentCount].name[strcspn(lib->students[lib->studentCount].name, "\n")] = '\0';

            // Validate name
            for (int j = 0; lib->students[lib->studentCount].name[j] != '\0'; j++)
            {
                if (!isalpha(lib->students[lib->studentCount].name[j]) && lib->students[lib->studentCount].name[j] != ' ')
                {
                    printf("❌ Invalid Name ❌\n");
                    return;
                }
            }

            // --------- EMAIL ----------
            printf("Enter Email Id: ");
            fgets(lib->students[i].email, 50, stdin);
            lib->students[i].email[strcspn(lib->students[i].email, "\n")] = '\0';

            // Validate characters
            for (int j = 0; lib->students[i].email[j] != '\0'; j++)
            {
                if (isspace(lib->students[i].email[j]) || isupper(lib->students[i].email[j]))
                {
                    printf("❌ Invalid Email ❌\n");
                    return;
                }
            }

            const char *at  = strchr(lib->students[i].email, '@');
            const char *dot = strstr(lib->students[i].email, ".com");

            if (!at)
            {
                printf("❌ Email must contain '@' ❌\n");
                return;
            }
            if (!dot || dot < at)
            {
                printf("❌ Email must contain '.com' after '@' ❌\n");
                return;
            }
            
            // --------- PHONE ----------
            printf("Enter Phone Number: ");
            fgets(lib->students[i].phone, 15, stdin);
            lib->students[i].phone[strcspn(lib->students[i].phone, "\n")] = '\0';

            // Phone checks
             if (strlen(lib->students[i].phone) != 10)
            {
                printf("❌ Phone number must be 10 digits ❌\n");
                return;
            }

            for (int j = 0; lib->students[i].phone[j] != '\0'; j++)
            {
                if (!isdigit(lib->students[i].phone[j]))
                {
                    printf("❌ Invalid Phone Number ❌\n");
                    return;
                }
            }
            // Duplicate phone
            for (int j = 0; j < lib->studentCount; j++)
            {
                if (strcmp(lib->students[j].phone, lib->students[i].phone) == 0)
                {
                    printf("❌ Phone number already exists ❌\n");
                    return;
                }
            }


            // --------- SAVE STUDENT ----------
            // ADD to list
            lib->studentCount++; 
            printf("\n✅ Student added successfully!\n");
            saveStudentToFile(lib);
}


void deleteStudent(struct Library *lib)
{
            printf("\n=================================== ALL STUDENT'S ===============================\n");
            printf("%-10s %-30s %-25s %-10s\n", "Roll No", "Name", "Email", "Phone No");
            printf("---------------------------------------------------------------------------------\n");
            for(int i = 0; i < lib->studentCount; i++)
            {
                
                printf("%-10d %-30s %-25s %-10s\n",lib->students[i].roll,lib->students[i].name,lib->students[i].email,lib->students[i].phone);
            }
            printf("\n=================================================================================\n");

            char repeat;
            do
            {
                int rollno;
                int foundindex = -1;
                            
                printf("Enter Roll No: ");
                scanf("%d",&rollno);

                for(int i = 0; i < lib->studentCount;i++)     // To find book by ID
                {
                    if(lib->students[i].roll == rollno)
                    {
                        foundindex = i;
                        printf("\n-------- Student Found --------\n");
                        printf("Roll No  :-    %d\n",lib->students[i].roll);
                        printf("Name    :-    %s\n",lib->students[i].name);
                        printf("Email   :-    %s\n",lib->students[i].email);
                        printf("Phone No :-    %s\n",lib->students[i].phone);                       
                        break;
                        
                    }  
                }
                if(foundindex == -1)
                {
                    printf("\n❌ Student Not Found ❌\n");
                }
                else
                {
                    int choice;
                    printf("\nPress 0 for Delete\nPress 1 Keep This Student info\n");
                    printf("Enter Your Choice:");
                    scanf("%d",&choice);

                    if(choice == 0)
                    {
                        for(int i = foundindex; i < lib->studentCount -1;i++)
                        {
                            lib->students[i] = lib->students[i + 1];
                        }
                        lib->studentCount--;
                        saveStudentToFile(lib);
                        printf("\n----- Student'S info Deleted -----\n");
                    }
                    else{
                        printf("\n----- Students's info Not Deleted -----\n");
                    }   
                }
                printf("\n----- You Want to Deleted Another info ?? -----\n");
                printf("\nFor YES Press 'Y'\nFor NO Press 'N'\n");
                scanf(" %c", &repeat);
        }while(repeat == 'Y' || repeat == 'y');            
}



void viewStudents(struct Library *lib)
{
            printf("\n=================================== ALL STUDENT'S ===============================\n");
            printf("%-10s %-30s %-25s %-10s\n", "Roll No", "Name", "Email", "Phone No");
            printf("---------------------------------------------------------------------------------\n");
            for(int i = 0; i < lib->studentCount; i++)
            {
                
                printf("%-10d %-30s %-25s %-10s\n",lib->students[i].roll,lib->students[i].name,lib->students[i].email,lib->students[i].phone);
            }
            printf("\n=================================================================================\n");

}

