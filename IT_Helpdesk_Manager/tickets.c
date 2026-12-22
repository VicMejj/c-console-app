#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#include "tickets.h"
#include "users.h"
#include "equipments.h"
#include "input.h"
#include "data_files.h"
#include "ui.h"

static TicketNode *ticketHead = NULL;

static TicketNode *findTicket(int id)
{
    TicketNode *node;
    for (node = ticketHead; node != NULL; node = node->next)
        if (node->data.id == id) return node;
    return NULL;
}

int ticketUsesEquipment(int equipmentId)
{
    TicketNode *node;
    for (node = ticketHead; node != NULL; node = node->next)
        if (node->data.equipmentId == equipmentId) return 1;
    return 0;
}

int ticketUsesUser(int userId)
{
    TicketNode *node;
    for (node = ticketHead; node != NULL; node = node->next)
        if (node->data.userId == userId) return 1;
    return 0;
}

static const char *priorityName(Priority priority)
{
    switch (priority) { case LOW: return "Low"; case MEDIUM: return "Medium"; case HIGH: return "High"; default: return "Unknown"; }
}

static const char *statusName(Status status)
{
    switch (status) { case PENDING: return "Pending"; case IN_PROGRESS: return "In progress"; case RESOLVED: return "Resolved"; default: return "Unknown"; }
}

static const char *userName(int id)
{
    int i;
    for (i = 0; i < userCount; i++) if (users[i].id == id) return users[i].name;
    return "Unknown user";
}

static int userExists(int id)
{
    int i;
    for (i = 0; i < userCount; i++) if (users[i].id == id) return 1;
    return 0;
}

static int nextTicketId(void)
{
    TicketNode *node;
    int maxId = 0;
    for (node = ticketHead; node != NULL; node = node->next)
        if (node->data.id > maxId) maxId = node->data.id;
    return maxId + 1;
}

static void readDescription(char *description, size_t capacity)
{
    for (;;) {
        size_t i;
        readLine("Description: ", description, capacity);
        if (description[0] == '\0') { puts("Description cannot be empty."); continue; }
        for (i = 0; description[i] != '\0'; i++) {
            if (description[i] == '|') break;
        }
        if (description[i] == '\0') return;
        puts("The '|' character is reserved for file storage.");
    }
}

static Priority readPriority(void)
{
    int value;
    do {
        puts("Priority: 1. Low  2. Medium  3. High");
        value = readInt("Select priority: ");
        if (value < LOW || value > HIGH) puts("Choose 1, 2, or 3.");
    } while (value < LOW || value > HIGH);
    return (Priority)value;
}

static Status readStatus(void)
{
    int value;
    do {
        puts("Status: 1. Pending  2. In progress  3. Resolved");
        value = readInt("Select status: ");
        if (value < PENDING || value > RESOLVED) puts("Choose 1, 2, or 3.");
    } while (value < PENDING || value > RESOLVED);
    return (Status)value;
}

int saveTickets(void)
{
    char path[512];
    FILE *file;
    TicketNode *node;
    if (!getDataFilePath("tickets.txt", path, sizeof(path))) return 0;
    file = fopen(path, "w");
    if (file == NULL) {
        printf("Could not save tickets to %s: %s\n", path, strerror(errno));
        return 0;
    }
    for (node = ticketHead; node != NULL; node = node->next) {
        Ticket *ticket = &node->data;
        if (fprintf(file, "%d|%d|%d|%d|%d|%s\n", ticket->id,
                    ticket->userId, ticket->equipmentId, (int)ticket->priority,
                    (int)ticket->status, ticket->description) < 0) {
            fclose(file);
            return 0;
        }
    }
    if (fclose(file) != 0) {
        printf("Could not finish writing %s.\n", path);
        return 0;
    }
    return 1;
}

void loadTickets(void)
{
    char path[512], line[512];
    FILE *file;
    Ticket value;
    TicketNode **tail = &ticketHead;
    freeTickets();
    if (!getDataFilePath("tickets.txt", path, sizeof(path)) ||
        (file = fopen(path, "r")) == NULL) {
        puts("No ticket data found; starting with an empty ticket list.");
        return;
    }
    while (fgets(line, sizeof(line), file) != NULL) {
        TicketNode *node;
        int priority, status;
        if (sscanf(line, "%d|%d|%d|%d|%d|%199[^\r\n]", &value.id,
                   &value.userId, &value.equipmentId, &priority, &status,
                   value.description) != 6 || value.id <= 0 ||
            priority < LOW || priority > HIGH || status < PENDING || status > RESOLVED ||
            !userExists(value.userId) ||
            (value.equipmentId != 0 && !equipmentExists(value.equipmentId)) ||
            findTicket(value.id) != NULL)
            continue;
        value.priority = (Priority)priority;
        value.status = (Status)status;
        node = (TicketNode *)malloc(sizeof(*node));
        if (node == NULL) break;
        node->data = value;
        node->next = NULL;
        *tail = node;
        tail = &node->next;
    }
    fclose(file);
    printf("Loaded ticket records from %s.\n", path);
}

void freeTickets(void)
{
    while (ticketHead != NULL) {
        TicketNode *next = ticketHead->next;
        free(ticketHead);
        ticketHead = next;
    }
}

static void printTicket(const Ticket *ticket)
{
    printf("#%-4d User %-5d %-18.18s Equipment %-5d %-18.18s %-9s %-12s\n",
           ticket->id, ticket->userId, userName(ticket->userId),
           ticket->equipmentId, equipmentName(ticket->equipmentId),
           priorityName(ticket->priority), statusName(ticket->status));
    printf("      %s\n", ticket->description);
}

static void listTickets(void)
{
    TicketNode *node;
    if (ticketHead == NULL) { puts("No tickets registered."); return; }
    puts("TICKET USER   USER NAME          EQUIPMENT NAME      PRIORITY  STATUS");
    puts("-----------------------------------------------------------------------");
    for (node = ticketHead; node != NULL; node = node->next) printTicket(&node->data);
}

static int chooseUser(void)
{
    int id;
    if (userCount == 0) { puts("Add a user before creating a ticket."); return -1; }
    displayUsers();
    do {
        id = readInt("User ID: ");
        if (!userExists(id)) puts("That user ID does not exist.");
    } while (!userExists(id));
    return id;
}

static int chooseEquipment(void)
{
    int id;
    displayEquipmentChoices();
    id = readInt("Equipment ID (0 if not applicable): ");
    while (id != 0 && !equipmentExists(id)) {
        puts("That equipment ID does not exist.");
        id = readInt("Equipment ID (0 if not applicable): ");
    }
    return id;
}

static void fillTicket(Ticket *ticket, int isNew)
{
    int userId = chooseUser();
    if (userId < 0) return;
    ticket->userId = userId;
    ticket->equipmentId = chooseEquipment();
    readDescription(ticket->description, sizeof(ticket->description));
    ticket->priority = readPriority();
    ticket->status = isNew ? PENDING : readStatus();
}

static void addTicket(void)
{
    TicketNode *node;
    TicketNode **tail;
    Ticket value;
    memset(&value, 0, sizeof(value));
    value.id = nextTicketId();
    fillTicket(&value, 1);
    if (value.userId == 0) return;
    node = (TicketNode *)malloc(sizeof(*node));
    if (node == NULL) { puts("Not enough memory to add ticket."); return; }
    node->data = value;
    node->next = NULL;
    tail = &ticketHead;
    while (*tail != NULL) tail = &(*tail)->next;
    *tail = node;
    if (!saveTickets()) {
        *tail = NULL;
        free(node);
        uiPrint(UI_COLOR_RED, "Ticket was not added because it could not be saved.\n");
    } else uiPrint(UI_COLOR_GREEN, "Ticket saved with ID %d (status: Pending).\n", value.id);
}

static void modifyTicket(void)
{
    int id = readInt("Ticket ID to modify: ");
    TicketNode *node = findTicket(id);
    Ticket before;
    if (node == NULL) { puts("Ticket not found."); return; }
    before = node->data;
    puts("Enter the updated ticket details:");
    fillTicket(&node->data, 0);
    if (!saveTickets()) { node->data = before; uiPrint(UI_COLOR_RED, "Save failed; previous ticket restored.\n"); }
    else uiPrint(UI_COLOR_GREEN, "Ticket updated.\n");
}

static void deleteTicket(void)
{
    int id = readInt("Ticket ID to delete: ");
    TicketNode **link = &ticketHead;
    while (*link != NULL && (*link)->data.id != id) link = &(*link)->next;
    if (*link == NULL) { puts("Ticket not found."); return; }
    {
        TicketNode *deleted = *link;
        *link = deleted->next;
        if (!saveTickets()) {
            deleted->next = *link;
            *link = deleted;
            uiPrint(UI_COLOR_RED, "Save failed; ticket restored.\n");
        } else { free(deleted); uiPrint(UI_COLOR_GREEN, "Ticket deleted.\n"); }
    }
}

static void searchTicket(void)
{
    TicketNode *node = findTicket(readInt("Ticket ID: "));
    if (node == NULL) puts("Ticket not found.");
    else printTicket(&node->data);
}

static void filterTickets(int filterType)
{
    int value, found = 0;
    TicketNode *node;
    if (filterType == 3) value = (int)readPriority();
    else if (filterType == 4) value = (int)readStatus();
    else {
        if (filterType == 1) displayUsers();
        value = readInt(filterType == 1 ? "User ID: " : "Equipment ID: ");
        if (filterType == 1 && !userExists(value)) { puts("User not found."); return; }
        if (filterType == 2 && value != 0 && !equipmentExists(value)) { puts("Equipment not found."); return; }
    }
    for (node = ticketHead; node != NULL; node = node->next) {
        Ticket *t = &node->data;
        int matches = filterType == 1 ? t->userId == value :
                      filterType == 2 ? t->equipmentId == value :
                      filterType == 3 ? (int)t->priority == value : (int)t->status == value;
        if (matches) { printTicket(t); found = 1; }
    }
    if (!found) puts("No tickets match that filter.");
}

void ticketsMenu(void)
{
    int choice;
    do {
        uiPrint(UI_COLOR_CYAN, "\n============== TICKET MANAGEMENT ==============\n");
        uiPrint(UI_COLOR_GREEN, "1. Create ticket\n2. List all tickets\n3. Search by ID\n4. Modify ticket\n5. Delete ticket\n6. Filter by user\n7. Filter by equipment\n8. Filter by priority\n9. Filter by status\n");
        uiPrint(UI_COLOR_YELLOW, "0. Back\n");
        choice = readInt("Choice: ");
        switch (choice) {
            case 1: addTicket(); break;
            case 2: listTickets(); break;
            case 3: searchTicket(); break;
            case 4: modifyTicket(); break;
            case 5: deleteTicket(); break;
            case 6: filterTickets(1); break;
            case 7: filterTickets(2); break;
            case 8: filterTickets(3); break;
            case 9: filterTickets(4); break;
            case 0: break;
            default: uiPrint(UI_COLOR_RED, "Invalid choice.\n");
        }
    } while (choice != 0);
}

void statisticsMenu(void)
{
    TicketNode *node;
    int total = 0, pending = 0, inProgress = 0, resolved = 0;
    int low = 0, medium = 0, high = 0;
    for (node = ticketHead; node != NULL; node = node->next) {
        total++;
        if (node->data.status == PENDING) pending++;
        else if (node->data.status == IN_PROGRESS) inProgress++;
        else if (node->data.status == RESOLVED) resolved++;
        if (node->data.priority == LOW) low++;
        else if (node->data.priority == MEDIUM) medium++;
        else if (node->data.priority == HIGH) high++;
    }
    uiPrint(UI_COLOR_CYAN, "\n========== HELP DESK STATISTICS ==========\n");
    printf("Registered users:       %d\n", userCount);
    printf("Total tickets:          %d\n", total);
    printf("Pending tickets:        %d\n", pending);
    printf("In progress tickets:    %d\n", inProgress);
    printf("Resolved tickets:       %d\n", resolved);
    printf("By priority: Low %d | Medium %d | High %d\n", low, medium, high);
}
