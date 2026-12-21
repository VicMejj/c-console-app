#ifndef EQUIPMENTS_H
#define EQUIPMENTS_H

#include "structures.h"

void loadEquipments(void);
void freeEquipments(void);
int saveEquipments(void);
int equipmentExists(int id);
const char *equipmentName(int id);
void displayEquipmentChoices(void);
void equipmentMenu(void);

#endif
