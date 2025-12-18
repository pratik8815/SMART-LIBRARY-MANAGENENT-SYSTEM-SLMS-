#ifndef ISSUE_H
#define ISSUE_H

#include "library.h"
void issueReturn(struct Library *lib);
void issueBook(struct Library *lib);
void returnBook(struct Library *lib);
void viewissueBook(struct Library *lib);

void loadissuedFromFile(struct Library *lib);

#endif