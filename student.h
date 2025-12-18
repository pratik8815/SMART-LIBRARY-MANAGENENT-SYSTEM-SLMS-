#ifndef STUDENT_H
#define STUDENT_H


#include "library.h"


void studentManagement(struct Library *lib);
void addStudent(struct Library *lib);
void deleteStudent(struct Library *lib);
void viewStudents(struct Library *lib);

void saveStudentToFile(struct Library *lib);
void loadStudentFromFile(struct Library *lib);

#endif