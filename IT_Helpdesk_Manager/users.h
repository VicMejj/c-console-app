#ifndef USERS_H
#define USERS_H

#include "structures.h"

extern User users[MAX_USERS];
extern int userCount;

void usersMenu(void);
void addUser(void);
void displayUsers(void);
void searchUser(void);
void modifyUser(void);
void deleteUser(void);

int saveUsers(void);
void loadUsers(void);

#endif