#ifndef PLAYER_H 
#define PLAYER_H 

// ==== Импорт библиотек ==== //
#include <stdio.h>
#include "utils.h"

// ==== Константы ==== //

// Инвентарь
#define SIZE         10  // Кол-во слотов в инвентаре 
#define MAX_ITEMS    10  // Сколько всего видов предметов (ID)
#define MAX_NAME_LEN 32  // Название предмета: 31 символ + '\0'

// ==== Структуры ==== //

// Для личого дела героя
typedef struct  
{
    int total_steps;         // Всего сделано шагов
    int resources_gathered;  // Всего собрано ресурсов
    int heals_collected;     // Всего собрано аптечек
    int monsters_killed;     // Всего убито монстров
    int max_floor_reached;   // Максимально достигнутый этаж
    int max_damage_dealt;    // Максимально нанесенный урон за удар
    int max_damage_taken;    // Максимально полученный урон за удар
    int min_floor_time_sec;  // Минимально потраченное время на прохождение этажа
    int total_time_sec;      // Суммарное время в игре
} Stats;

// Данные о персонаже
typedef struct player
{
    char name[32];
    int inventory[10];      // Массив слотов инвентаря (ID предметов)
    int hp;                 // Текущее здоровье
    int max_hp;             // Максимальное здоровье
    int stamina;            // Текущая выносливость
    int max_stamina;        // Максимальная выносливость
    int gold;               // Золото
    int maps_drawn;         // Сколько карт зарисовано (на продажу)
    int attack;             // Базовая сила удара/добычи
    int defense;            // Защита

    Stats stats; // Структура личого дела героя
} Player;

// ==== Прототипы функций ==== //
void showInventory(const int inventory[], char item_names[MAX_ITEMS][MAX_NAME_LEN]);
void putItem(int inventory[], char item_names[MAX_ITEMS][MAX_NAME_LEN]);
void deleteItem(int inventory[]);
void clearTrash(int inventory[]);
void findItem(const int inventory[], char item_names[MAX_ITEMS][MAX_NAME_LEN]);
Player* create_player(void);
void free_player(Player *p);
void print_player_card(const Player *p, char item_names[MAX_ITEMS][MAX_NAME_LEN]);
int playerExist(Player *p);
void write_adventure_report(Player *p, int day, int floor_reached, int is_dead, 
                            int start_gold, int start_kills, int start_resources);
int playerSleep(Player *p, GameTime *t);

#endif