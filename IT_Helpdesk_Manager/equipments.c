#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#include "equipments.h"
#include "tickets.h"
#include "input.h"
#include "data_files.h"
#include "ui.h"

static EquipmentNode *equipmentHead = NULL;

static void readRequired(const char *prompt, char *value, size_t capacity)
{
    for (;;) {
        size_t i;
        int hasPipe = 0;
        readLine(prompt, value, capacity);
        if (value[0] == '\0') {
            puts("This field cannot be empty.");
            continue;
        }
        for (i = 0; value[i] != '\0'; i++) {
            if (value[i] == '|') hasPipe = 1;
        }
        if (!hasPipe) return;
        puts("The '|' character is reserved for file storage.");
    }
}

static EquipmentNode *findEquipment(int id)
{
    EquipmentNode *node;
    for (node = equipmentHead; node != NULL; node = node->next)
        if (node->data.id == id) return node;
    return NULL;
}

int equipmentExists(int id)
{
    return findEquipment(id) != NULL;
}

const char *equipmentName(int id)
{
    EquipmentNode *node = findEquipment(id);
    return node != NULL ? node->data.name : "None";
}

static int nextEquipmentId(void)
{
    EquipmentNode *node;
    int maxId = 0;
    for (node = equipmentHead; node != NULL; node = node->next)
        if (node->data.id > maxId) maxId = node->data.id;
    return maxId + 1;
}

int saveEquipments(void)
{
    char path[512];
    FILE *file;
    EquipmentNode *node;
    if (!getDataFilePath("equipments.txt", path, sizeof(path))) return 0;
    file = fopen(path, "w");
    if (file == NULL) {
        printf("Could not save equipment data to %s: %s\n", path, strerror(errno));
        return 0;
    }
    for (node = equipmentHead; node != NULL; node = node->next) {
        if (fprintf(file, "%d|%s|%s|%s|%s\n", node->data.id,
                    node->data.name, node->data.type, node->data.brand,
                    node->data.serialNumber) < 0) {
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

void loadEquipments(void)
{
    char path[512], line[256];
    FILE *file;
    Equipment value;
    EquipmentNode **tail = &equipmentHead;
    freeEquipments();
    if (!getDataFilePath("equipments.txt", path, sizeof(path)) ||
        (file = fopen(path, "r")) == NULL) {
        puts("No equipment data found; starting with an empty equipment list.");
        return;
    }
    while (fgets(line, sizeof(line), file) != NULL) {
        EquipmentNode *node;
        if (sscanf(line, "%d|%49[^|]|%49[^|]|%49[^|]|%49[^\r\n]",
                   &value.id, value.name, value.type, value.brand,
                   value.serialNumber) != 5 || value.id <= 0 || findEquipment(value.id) != NULL)
            continue;
        node = (EquipmentNode *)malloc(sizeof(*node));
        if (node == NULL) break;
        node->data = value;
        node->next = NULL;
        *tail = node;
        tail = &node->next;
    }
    fclose(file);
    printf("Loaded equipment records from %s.\n", path);
}

void freeEquipments(void)
{
    while (equipmentHead != NULL) {
        EquipmentNode *next = equipmentHead->next;
        free(equipmentHead);
        equipmentHead = next;
    }
}

static void printEquipment(const Equipment *item)
{
    printf("%-5d %-22s %-16s %-16s %-20s\n", item->id, item->name,
           item->type, item->brand, item->serialNumber);
}

static void listEquipments(void)
{
    EquipmentNode *node;
    if (equipmentHead == NULL) { puts("No equipment registered."); return; }
    puts("ID    NAME                   TYPE             BRAND            SERIAL");
    puts("--------------------------------------------------------------------------");
    for (node = equipmentHead; node != NULL; node = node->next) printEquipment(&node->data);
}

void displayEquipmentChoices(void)
{
    EquipmentNode *node;
    if (equipmentHead == NULL) { puts("No equipment registered; enter 0 for none."); return; }
    puts("Available equipment:");
    for (node = equipmentHead; node != NULL; node = node->next)
        printf("  ID %d: %s (%s, %s)\n", node->data.id, node->data.name,
               node->data.type, node->data.serialNumber);
}

static void addEquipment(void)
{
    EquipmentNode *node = (EquipmentNode *)calloc(1, sizeof(*node));
    EquipmentNode **tail;
    if (node == NULL) { puts("Not enough memory to add equipment."); return; }
    node->data.id = nextEquipmentId();
    puts("\n--- Add equipment ---");
    readRequired("Name: ", node->data.name, sizeof(node->data.name));
    readRequired("Type (PC, printer, server...): ", node->data.type, sizeof(node->data.type));
    readRequired("Brand: ", node->data.brand, sizeof(node->data.brand));
    readRequired("Serial number: ", node->data.serialNumber, sizeof(node->data.serialNumber));
    tail = &equipmentHead;
    while (*tail != NULL) tail = &(*tail)->next;
    *tail = node;
    if (!saveEquipments()) {
        *tail = NULL;
        free(node);
        uiPrint(UI_COLOR_RED, "Equipment was not added because it could not be saved.\n");
        return;
    }
    uiPrint(UI_COLOR_GREEN, "Equipment saved with ID %d.\n", node->data.id);
}

static void modifyEquipment(void)
{
    int id = readInt("Equipment ID to modify: ");
    EquipmentNode *node = findEquipment(id);
    Equipment previous;
    if (node == NULL) { puts("Equipment not found."); return; }
    previous = node->data;
    readRequired("New name: ", node->data.name, sizeof(node->data.name));
    readRequired("New type: ", node->data.type, sizeof(node->data.type));
    readRequired("New brand: ", node->data.brand, sizeof(node->data.brand));
    readRequired("New serial number: ", node->data.serialNumber, sizeof(node->data.serialNumber));
    if (!saveEquipments()) { node->data = previous; uiPrint(UI_COLOR_RED, "Save failed; previous values restored.\n"); }
    else uiPrint(UI_COLOR_GREEN, "Equipment updated.\n");
}

static void deleteEquipment(void)
{
    int id = readInt("Equipment ID to delete: ");
    EquipmentNode **link = &equipmentHead;
    while (*link != NULL && (*link)->data.id != id) link = &(*link)->next;
    if (*link == NULL) { puts("Equipment not found."); return; }
    if (ticketUsesEquipment(id)) { puts("This equipment is referenced by a ticket. Remove or edit those tickets first."); return; }
    {
        EquipmentNode *deleted = *link;
        *link = deleted->next;
        if (!saveEquipments()) {
            deleted->next = *link;
            *link = deleted;
            uiPrint(UI_COLOR_RED, "Save failed; equipment restored.\n");
        } else {
            free(deleted);
            uiPrint(UI_COLOR_GREEN, "Equipment deleted.\n");
        }
    }
}

static void searchEquipment(void)
{
    int id = readInt("Equipment ID: ");
    EquipmentNode *node = findEquipment(id);
    if (node == NULL) puts("Equipment not found.");
    else { puts("ID    NAME                   TYPE             BRAND            SERIAL"); printEquipment(&node->data); }
}

void equipmentMenu(void)
{
    int choice;
    do {
        uiPrint(UI_COLOR_CYAN, "\n========== EQUIPMENT MANAGEMENT ==========\n");
        uiPrint(UI_COLOR_GREEN, "1. Add equipment\n2. List equipment\n3. Search by ID\n4. Modify equipment\n5. Delete equipment\n");
        uiPrint(UI_COLOR_YELLOW, "0. Back\n");
        choice = readInt("Choice: ");
        switch (choice) {
            case 1: addEquipment(); break;
            case 2: listEquipments(); break;
            case 3: searchEquipment(); break;
            case 4: modifyEquipment(); break;
            case 5: deleteEquipment(); break;
            case 0: break;
            default: uiPrint(UI_COLOR_RED, "Invalid choice.\n");
        }
    } while (choice != 0);
}
