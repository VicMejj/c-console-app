
#include <stdio.h>

#include "structures.h"
#include "input.h"
#include "users.h"
#include "equipments.h"
#include "tickets.h"
#include "ui.h"

// Shared application data
User users[MAX_USERS];
int userCount = 0;

// Main menu
void displayMenu(void)
{
    uiPrint(UI_COLOR_CYAN, "\n========================================\n        IT HELPDESK MANAGER\n========================================\n");
    uiPrint(UI_COLOR_GREEN,
            "1. User Management\n2. Equipment Management\n3. Ticket Management\n4. Statistics and Reports\n");
    uiPrint(UI_COLOR_YELLOW, "0. Exit\n");
    uiPrint(UI_COLOR_CYAN, "========================================\n");
}

int main(void)
{
    int choice;
    uiInit();
    loadUsers();
    loadEquipments();
    loadTickets();

    do {

        displayMenu();

        choice = readInt("Enter your choice: ");

        switch (choice) {

            case 1:
                usersMenu();
                break;

            case 2:
                equipmentMenu();
                break;

            case 3:
                ticketsMenu();
                break;

            case 4:
                statisticsMenu();
                break;

            case 0:
                uiPrint(UI_COLOR_CYAN, "\nThank you for using IT Helpdesk Manager!\n");
                break;

            default:
                uiPrint(UI_COLOR_RED, "\nInvalid choice! Please try again.\n");
        }

    } while (choice != 0);

    freeTickets();
    freeEquipments();
    return 0;
}
