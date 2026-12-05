#include "save.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define SAVE_VERSION 1

// ДЛЯ СОХРАНЕНИЯ
int save_player(const Player *p, const GameTime *t, const char *filename) 
{
    if (p == NULL || t == NULL || filename == NULL) return 0;

    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        printf("Ошибка: не удалось открыть файл %s для записи\n", filename);
        return 0;}

    fprintf(f, "SAVE_VERSION %d\n", SAVE_VERSION);
    fprintf(f, "NAME %s\n", p->name);
    fprintf(f, "HP %d %d\n", p->hp, p->max_hp);
    fprintf(f, "STAMINA %d %d\n", p->stamina, p->max_stamina);
    fprintf(f, "GOLD %d\n", p->gold);
    fprintf(f, "MAPS_DRAWN %d\n", p->maps_drawn);
    fprintf(f, "ATTACK %d\n", p->attack);
    fprintf(f, "DEFENSE %d\n", p->defense);
    fprintf(f, "DAY %d\n", t->day);
    fprintf(f, "HOUR %d\n", t->hour);

    // Инвентарь
    fprintf(f, "INVENTORY");
    for (int i = 0; i < SIZE; i++)
        fprintf(f, " %d", p->inventory[i]);
    fprintf(f, "\n");

    // Статистика
    fprintf(f, "STATS %d %d %d %d %d %d %d %d %d\n",
        p->stats.total_steps,
        p->stats.resources_gathered,
        p->stats.heals_collected,
        p->stats.monsters_killed,
        p->stats.max_floor_reached,
        p->stats.max_damage_dealt,
        p->stats.max_damage_taken,
        p->stats.min_floor_time_sec,
        p->stats.total_time_sec);

    fclose(f);
    return 1;
}

// ДЛЯ ЗАГРУЗКИ ПЕРСОНАЖА
Player* load_player(GameTime *t, const char *filename) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        printf("Ошибка: файл сохранения \"%s\" не найден\n", filename);
        return NULL;}

    Player *p = (Player*)malloc(sizeof(Player));
    if (p == NULL) {
        fclose(f);
        printf("Ошибка выделения памяти\n");
        return NULL;}

    // Обнуляем
    memset(p, 0, sizeof(Player));

    char line[256];
    int version = 0;
    int loaded_ok = 1;

    while (fgets(line, sizeof(line), f)) {
        line[strcspn(line, "\r\n")] = 0; // Убираем \n

        if (strncmp(line, "SAVE_VERSION ", 13) == 0) {
            sscanf(line + 13, "%d", &version);}
        else if (strncmp(line, "NAME ", 5) == 0) {
            strncpy(p->name, line + 5, MAX_NAME_LEN - 1);}
        else if (strncmp(line, "HP ", 3) == 0) {
            sscanf(line + 3, "%d %d", &p->hp, &p->max_hp);}
        else if (strncmp(line, "STAMINA ", 8) == 0) {
            sscanf(line + 8, "%d %d", &p->stamina, &p->max_stamina);}
        else if (strncmp(line, "GOLD ", 5) == 0) {
            sscanf(line + 5, "%d", &p->gold);}
        else if (strncmp(line, "MAPS_DRAWN ", 11) == 0) {
            sscanf(line + 11, "%d", &p->maps_drawn);}
        else if (strncmp(line, "ATTACK ", 7) == 0) {
            sscanf(line + 7, "%d", &p->attack);}
        else if (strncmp(line, "DEFENSE ", 8) == 0) {
            sscanf(line + 8, "%d", &p->defense);}
        else if (strncmp(line, "DAY ", 4) == 0) {
            sscanf(line + 4, "%d", &t->day);}
        else if (strncmp(line, "HOUR ", 5) == 0) {
            sscanf(line + 5, "%d", &t->hour);}
        else if (strncmp(line, "INVENTORY ", 10) == 0) {
            sscanf(line + 10, "%d %d %d %d %d %d %d %d %d %d",
                &p->inventory[0], &p->inventory[1], &p->inventory[2],
                &p->inventory[3], &p->inventory[4], &p->inventory[5],
                &p->inventory[6], &p->inventory[7], &p->inventory[8],
                &p->inventory[9]);}
        else if (strncmp(line, "STATS ", 6) == 0) {
            sscanf(line + 6, "%d %d %d %d %d %d %d %d %d",
                &p->stats.total_steps,
                &p->stats.resources_gathered,
                &p->stats.heals_collected,
                &p->stats.monsters_killed,
                &p->stats.max_floor_reached,
                &p->stats.max_damage_dealt,
                &p->stats.max_damage_taken,
                &p->stats.min_floor_time_sec,
                &p->stats.total_time_sec);
        }
    }

    fclose(f);

    if (version != SAVE_VERSION) {
        printf("Предупреждение: версия сохранения отличается\n");
    }

    printf("Персонаж \"%s\" успешно загружен!\n", p->name);
    return p;
}

// Создаёт резервную копию файла (save.txt → save.bak)
int create_backup(const char *filename) {
    FILE *src = fopen(filename, "r");
    if (src == NULL) {
        return 0;
    }

    FILE *dst = fopen("save.bak", "w");
    if (dst == NULL) {
        fclose(src);
        printf("Ошибка: не удалось создать файл бэкапа save.bak\n");
        return 0;
    }

    char buffer[256];
    while (fgets(buffer, sizeof(buffer), src) != NULL) {
        fputs(buffer, dst);
    }

    fclose(src);
    fclose(dst);
    return 1; // Если успешно
}

// Для автосейва
void autosave(const Player *p, const GameTime *t) {
    if (p == NULL) return;

    if (save_player(p, t, "autosave.txt")) {
        printf("\n[Автосохранение выполнено]\n");
    }
}

// Для бэкапа
int restore_from_backup(void) {
    FILE *src = fopen("save.bak", "r");
    if (src == NULL) {
        printf("Бэкап save.bak не найден!\n");
        return 0;}

    FILE *dst = fopen("save.txt", "w");
    if (dst == NULL) {
        fclose(src);
        printf("Не удалось создать save.txt\n");
        return 0;}

    char buffer[256];
    while (fgets(buffer, sizeof(buffer), src) != NULL) {
        fputs(buffer, dst);}

    fclose(src);
    fclose(dst);
    printf("save.txt успешно восстановлен из бэкапа!\n");
    return 1;
}