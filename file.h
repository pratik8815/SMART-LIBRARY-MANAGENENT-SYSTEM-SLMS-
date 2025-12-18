#ifndef FILE_H
#define FILE_H

#include "library.h"
#include "student.h"
// for library books
void saveDataToFile(struct Library *lib);
void loadDataFromFile(struct Library *lib);

// for students
void saveStudentToFile(struct Library *lib);    
void loadStudentFromFile(struct Library *lib);

// for issue book
void loadissuedFromFile(struct Library *lib);

// for returning book
void saveOneIssuedRecord(struct Issue *i);
void saveAllIssuedToFile(struct Library *lib);

#endif