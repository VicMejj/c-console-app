

#ifndef STRUCTURES_H
#define STRUCTURES_H

#define MAX_USERS 100
#define MAX_NAME 50
#define MAX_EMAIL 80
#define MAX_PHONE 20
#define MAX_DESCRIPTION 200

typedef enum {
    LOW = 1,
    MEDIUM,
    HIGH
} Priority;

typedef enum {
    PENDING = 1,
    IN_PROGRESS,
    RESOLVED
} Status;

typedef struct {
    int id;
    char name[MAX_NAME];
    char email[MAX_EMAIL];
    char phone[MAX_PHONE];
} User;

typedef struct {
    int id;
    char name[MAX_NAME];
    char type[MAX_NAME];
    char brand[MAX_NAME];
    char serialNumber[MAX_NAME];
} Equipment;

typedef struct EquipmentNode {
    Equipment data;
    struct EquipmentNode *next;
} EquipmentNode;

typedef struct {
    int id;
    int userId;
    int equipmentId;
    char description[MAX_DESCRIPTION];
    Priority priority;
    Status status;
} Ticket;

typedef struct TicketNode {
    Ticket data;
    struct TicketNode *next;
} TicketNode;

#endif
