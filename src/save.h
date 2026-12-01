#ifndef SAVE_H
#define SAVE_H

#include "player.h"
#include "utils.h"

// Основные функции
int save_player(const Player *p, const GameTime *t, const char *filename);
Player* load_player(GameTime *t, const char *filename);

// Автосохранение и бэкап
int create_backup(const char *filename);
int restore_from_backup(void);
void autosave(const Player *p, const GameTime *t);

#endif