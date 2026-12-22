
#include <stdio.h>
#include <string.h>
#include <errno.h>

#include "users.h"
#include "input.h"
#include "tickets.h"
#include "data_files.h"
#include "ui.h"

// Find a user by ID.
// Returns the array index if found, otherwise -1.
static int findUserIndexById(int id)
{
    int i;

    for (i = 0; i < userCount; i++) {
        if (users[i].id == id) {
            return i;
        }
    }

    return -1;
}

// Read a required text field.
static void readRequiredField(
    const char *prompt,
    char *destination,
    size_t size)
{
    do {
        size_t i;
        int hasPipe = 0;
        readLine(prompt, destination, size);

        if (strlen(destination) == 0) {
            printf("This field cannot be empty!\n");
            continue;
        }
        for (i = 0; destination[i] != '\0'; i++)
            if (destination[i] == '|') hasPipe = 1;
        if (!hasPipe) return;
        printf("The '|' character is reserved for file storage.\n");

    } while (1);
}

// Generate the next available user ID.
static int generateUserId(void)
{
    int i;
    int maxId = 0;

    for (i = 0; i < userCount; i++) {
        if (users[i].id > maxId) {
            maxId = users[i].id;
        }
    }

    return maxId + 1;
}


// Save all users into users.txt
int saveUsers(void)
{
    FILE *file;
    int i;
    char path[512];

    if (!getDataFilePath("users.txt", path, sizeof(path))) return 0;
    file = fopen(path, "w");

    if (file == NULL) {
        printf("Error: Cannot open %s for writing: %s\n", path, strerror(errno));
        return 0;
    }

    for (i = 0; i < userCount; i++) {

        if (fprintf(file, "%d|%s|%s|%s\n",
                users[i].id,
                users[i].name,
                users[i].email,
                users[i].phone) < 0) {
            fclose(file);
            printf("Error: Could not write user data.\n");
            return 0;
        }
    }

    if (fclose(file) != 0) {
        printf("Error: Cannot close users.txt correctly!\n");
        return 0;
    }

    return 1;
}

// Load users from users.txt at application startup
void loadUsers(void)
{
    FILE *file;
    char line[250];
    User loadedUser;
    char path[512];

    userCount = 0;

    if (!getDataFilePath("users.txt", path, sizeof(path))) return;
    file = fopen(path, "r");

    if (file == NULL) {
        printf("No previous user data found. Starting fresh. Data will be saved to %s.\n", path);
        return;
    }

    while (userCount < MAX_USERS &&
           fgets(line, sizeof(line), file) != NULL) {

        if (sscanf(line,
                   "%d|%49[^|]|%79[^|]|%19[^\r\n]",
                   &loadedUser.id,
                   loadedUser.name,
                   loadedUser.email,
                   loadedUser.phone) == 4) {

            if (loadedUser.id > 0) {
                users[userCount] = loadedUser;
                userCount++;
            }
        }
    }

    fclose(file);

    printf("\nSuccessfully loaded %d user(s)!\n", userCount);
}


// 1. Add a user
void addUser(void)
{
    User newUser;

    if (userCount >= MAX_USERS) {
        printf("\nMaximum number of users reached!\n");
        return;
    }

    printf("\n========== ADD NEW USER ==========\n");

    newUser.id = generateUserId();

    readRequiredField(
        "Enter full name: ",
        newUser.name,
        sizeof(newUser.name)
    );

    readRequiredField(
        "Enter email: ",
        newUser.email,
        sizeof(newUser.email)
    );

    readRequiredField(
        "Enter phone number: ",
        newUser.phone,
        sizeof(newUser.phone)
    );
    users[userCount] = newUser;
    userCount++;

    if (saveUsers()) {
        uiPrint(UI_COLOR_GREEN, "\nUser successfully added and saved!\n");
    }
    else {
        userCount--;
        uiPrint(UI_COLOR_RED, "\nUser was not added because saving failed.\n");
        return;
    }

    printf("Generated User ID: %d\n", newUser.id);
}

// 2. Display all users
void displayUsers(void)
{
    int i;

    printf("\n================ USER LIST ================\n");

    if (userCount == 0) {
        printf("No users registered yet.\n");
        return;
    }

    printf("%-6s %-25s %-30s %-15s\n",
           "ID", "NAME", "EMAIL", "PHONE");

    printf("-------------------------------------------------------------\n");

    for (i = 0; i < userCount; i++) {

        printf("%-6d %-25s %-30s %-15s\n",
               users[i].id,
               users[i].name,
               users[i].email,
               users[i].phone);
    }

    printf("-------------------------------------------------------------\n");
    printf("Total users: %d\n", userCount);
}

// 3. Search for a user
void searchUser(void)
{
    int id;
    int index;

    printf("\n========== SEARCH USER ==========\n");

    id = readInt("Enter user ID: ");

    index = findUserIndexById(id);

    if (index == -1) {
        printf("\nUser not found!\n");
        return;
    }

    printf("\nUser found!\n");
    printf("ID    : %d\n", users[index].id);
    printf("Name  : %s\n", users[index].name);
    printf("Email : %s\n", users[index].email);
    printf("Phone : %s\n", users[index].phone);
}

// 4. Modify a user
void modifyUser(void)
{
    int id;
    int index;
    User previous;

    printf("\n========== MODIFY USER ==========\n");

    id = readInt("Enter user ID to modify: ");

    index = findUserIndexById(id);

    if (index == -1) {
        printf("\nUser not found!\n");
        return;
    }

    previous = users[index];
    printf("\nEnter the new information:\n");

    readRequiredField(
        "New full name: ",
        users[index].name,
        sizeof(users[index].name)
    );

    readRequiredField(
        "New email: ",
        users[index].email,
        sizeof(users[index].email)
    );

    readRequiredField(
        "New phone number: ",
        users[index].phone,
        sizeof(users[index].phone)
    );

    if (saveUsers()) {
        uiPrint(UI_COLOR_GREEN, "\nUser successfully updated and saved!\n");
    }
    else {
        users[index] = previous;
        uiPrint(UI_COLOR_RED, "\nUpdate was not applied because saving failed.\n");
    }
}

// 5. Delete a user
void deleteUser(void)
{
    int id;
    int index;
    int i;
    char confirmation[10];
    User deleted;

    printf("\n========== DELETE USER ==========\n");

    id = readInt("Enter user ID to delete: ");

    index = findUserIndexById(id);

    if (index == -1) {
        printf("\nUser not found!\n");
        return;
    }

    if (ticketUsesUser(id)) {
        printf("This user is referenced by a ticket. Remove or edit those tickets first.\n");
        return;
    }

    printf("User: %s\n", users[index].name);

    readLine("Are you sure? (y/n): ",
             confirmation,
             sizeof(confirmation));

    if (strcmp(confirmation, "y") != 0 &&
        strcmp(confirmation, "Y") != 0) {

        printf("\nDeletion cancelled.\n");
        return;
    }

    deleted = users[index];
    // Shift the remaining array elements to the left.
    for (i = index; i < userCount - 1; i++) {
        users[i] = users[i + 1];
    }

    userCount--;

    if (saveUsers()) {
        uiPrint(UI_COLOR_GREEN, "\nUser successfully deleted and changes saved!\n");
    }
    else {
        for (i = userCount; i > index; i--) users[i] = users[i - 1];
        users[index] = deleted;
        userCount++;
        uiPrint(UI_COLOR_RED, "\nUser was not deleted because saving failed.\n");
    }
}

// User management submenu
void usersMenu(void)
{
    int choice;

    do {
        uiPrint(UI_COLOR_CYAN, "\n====================================\n          USER MANAGEMENT\n====================================\n");
        uiPrint(UI_COLOR_GREEN, "1. Add User\n2. Display All Users\n3. Search User\n4. Modify User\n5. Delete User\n");
        uiPrint(UI_COLOR_YELLOW, "0. Back to Main Menu\n");
        uiPrint(UI_COLOR_CYAN, "====================================\n");

        choice = readInt("Enter your choice: ");

        switch (choice) {

            case 1:
                addUser();
                break;

            case 2:
                displayUsers();
                break;

            case 3:
                searchUser();
                break;

            case 4:
                modifyUser();
                break;

            case 5:
                deleteUser();
                break;

            case 0:
                printf("\nReturning to main menu...\n");
                break;

            default:
                uiPrint(UI_COLOR_RED, "\nInvalid choice! Try again.\n");
        }

    } while (choice != 0);
}
