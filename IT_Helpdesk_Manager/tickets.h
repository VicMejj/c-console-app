#ifndef TICKETS_H
#define TICKETS_H

#include "structures.h"

void loadTickets(void);
void freeTickets(void);
int saveTickets(void);
void ticketsMenu(void);
void statisticsMenu(void);
int ticketUsesEquipment(int equipmentId);
int ticketUsesUser(int userId);

#endif
