#ifndef LIBRARY_H
#define LIBRARY_H



struct Book {
    int id;
    char title[50];
    char author[50];
    int quantity;
};

struct Student {
    int roll;
    char name[50];
    char email[50];
    char phone[15];
    
};
struct Issue {
    int bookId;
    int roll;
    char name[50];
    char issueDate[12];
    char returnDate[12];

};
struct Library {
    struct Book books[100];
   struct Student students[200];
    struct Issue issues[100];

    int bookCount;
    int studentCount;
    int issueCount;
};

void bookManagement(struct Library *lib);
void studentManagement(struct Library *lib);
void issueReturn(struct Library *lib);
void searchBook(struct Library *lib);
void exitProgram(struct Library *lib);

// Books
void saveDataToFile(struct Library *lib);
void loadDataFromFile(struct Library *lib);

#endif


