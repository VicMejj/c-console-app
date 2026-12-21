
#include <stdio.h>

#include "structures.h"
#include "input.h"
#include "users.h"
#include "equipments.h"
#include "tickets.h"

// Shared application data
User users[MAX_USERS];
int userCount = 0;

// Main menu
void displayMenu(void)
{
    printf("\n");
    printf("========================================\n");
    printf("        IT HELPDESK MANAGER\n");
    printf("========================================\n");

    printf("1. User Management\n");
    printf("2. Equipment Management\n");
    printf("3. Ticket Management\n");
    printf("4. Statistics and Reports\n");
    printf("0. Exit\n");

    printf("========================================\n");
}

int main(void)
{
    int choice;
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
                printf("\nThank you for using IT Helpdesk Manager!\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while (choice != 0);

    freeTickets();
    freeEquipments();
    return 0;
}
