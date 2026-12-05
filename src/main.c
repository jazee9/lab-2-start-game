// ======== ИМПОРТ ========⁡ //
// Библиотеки
#include <time.h> // Для рандомных чисел
#include <stdio.h> // Для ввода и вывода 
#include <stdlib.h> // Для ввода и вывода 
// Подключение файлов
#include "utils.h"
#include "player.h"
#include "map.h"
#include "entity.h"
#include "save.h"

// ========= ПРОТОТИПЫ ======== //
void printMenu(const char *farmer);
void showTime(int day, int hour);
void showInventory(const int inventory[], char item_names[MAX_ITEMS][MAX_NAME_LEN]);
void putItem(int inventory[], char item_names[MAX_ITEMS][MAX_NAME_LEN]);
void deleteItem(int inventory[]);
void clearTrash(int inventory[]);
void findItem(const int inventory[], char item_names[MAX_ITEMS][MAX_NAME_LEN]);
void write_diary(const char *farmer, int day, int hour, const int inventory[], char item_names[MAX_ITEMS][MAX_NAME_LEN]);
void timeMenu(Player *p, GameTime *t);
void skipTime(GameTime *t);
void sell_maps(Player *p);
int playerExist(Player *p);
int save_player(const Player *p, const GameTime *t, const char *filename);
void save_and_load_farmer(Player **player, GameTime *t);

// ====================== MAIN ====================⁡ //
int main(int argc, char *argv[]) 
{
    // Что бы rand() не выдавал одну и ту же последовательность 
    srand((unsigned)time(NULL)); 

    // Обработка флага --restore
    if (argc > 1 && strcmp(argv[1], "--restore") == 0) {
        restore_from_backup();
        // player = load_player(&time, "save.txt");
        return 0;   // или продолжить выполнение, как хочешь
    }


    GameTime time = {1, 8}; // Инициализация времени 
    char item_names[MAX_ITEMS][MAX_NAME_LEN]; // Создаем таблицу для названий предметов 10/32 - 1 ('\0') 
    Player *player = NULL; // Cоздаем указатель на игрока
    loadItemNames(item_names, "items.txt"); // Читаем названия из items.txt

    // Старт с сохранением
    if (argc > 1) {
        printf("Попытка загрузить сохранение из файла %s\n", argv[1]);
        player = load_player(&time, argv[1]);
        if (player != NULL) {
            printf("Персонаж успешно загружен! Можно играть.\n");
        } else printf("Не удалось загрузить файл. Запуск в обычном режиме.\n");
    }

    int choice;
    do {
        printMenu(player ? player->name : "Не создан"); 
        choice = readInt(); // Выбор варианта пользователем

        switch (choice) 
        {
        // ВЫХОД 
        case 0: printf("Выход...\n"); free_player(player); break; 
        // СОЗДАТЬ / ПЕРЕСОЗДАТЬ      
        case 1: system("clear");
                if (player != NULL) {
                        printf("Персонаж уже существует! Пересоздать его? (1 - Да, 0 - Нет): ");
                        if (readInt() == 1) {
                            free_player(player);
                            player = NULL;
                        } else break;}
                player = create_player(); break;
        // КАРТОЧКА ПЕРСОНАЖА 
        case 2: system("clear"); if (!playerExist(player)) break;
                print_player_card(player, item_names); break;
        // УПРАВЛЕНИЕ ВРЕМЕНЕМ
        case 3: system("clear"); if (!playerExist(player)) break;
                timeMenu(player, &time); break; // Вызов подменю
        // ПОСМОТРЕТЬ ИНВЕНТАРЬ
        case 4: system("clear"); if (!playerExist(player)) break;
                printf("\n> Инвентарь:\n");
                showInventory(player -> inventory, item_names); break;
        // ПОЛОЖИТЬ ПРЕДМЕТ В СЛОТ
        case 5: system("clear"); if (!playerExist(player)) break;
                putItem(player -> inventory, item_names); break; 
        // ВЫБРОСИТЬ ПРЕДМЕТ
        case 6: system("clear"); if (!playerExist(player)) break;
                deleteItem(player -> inventory); break; 
        // ОЧИСТИТЬ МУСОР ИНВЕНТАРЯ
        case 7: system("clear"); if (!playerExist(player)) break;
                clearTrash(player -> inventory); break;
        // НАЙТИ ПРЕДМЕТ В ИНВЕНТАРЕ
        case 8: system("clear"); if (!playerExist(player)) break;
                findItem(player -> inventory, item_names); break;      
        // ЗАПИСАТЬ СОСТОЯНИЕ В ДНЕВНИК ФЕРМЕРА
        case 9: system("clear"); if (!playerExist(player)) break;
                write_diary(player -> name, time.day, time.hour, player -> inventory, item_names); break;
        // АНАЛИЗ ЛОГА
        case 10: system("clear"); if (!playerExist(player)) break;
                analyzeLog(); break; 
        // ПРОДАТЬ КАРТЫ
        case 11: system("clear"); if (!playerExist(player)) break;
                sell_maps(player); break;
        // ПРИКЛЮЧЕНИЕ
        case 12: system("clear"); if (!playerExist(player)) break;
                forestRingAdventure(player, &time, item_names); break;
        // ЗАГРУЗИТЬ / СОХРАНИТЬ ПЕРСОНАЖА
        case 13: system("clear"); save_and_load_farmer(&player, &time); break;
        default: system("clear"); printf("Нет такого пункта меню.\n"); break;
        } 
    } while (choice != 0);
    return 0;
}

// ================ ФУНКЦИИ ================ //
// ⁡⁢Для вывода меню
void printMenu(const char *farmer) 
{
    printf("\n====== МЕНЮ | Фермер: %s ======\n", farmer);
    printf("\n1.  - Создать / пересоздать персонажа\n");
    printf("2.  - Карточка персонажа\n");
    printf("3.  - Управление временем\n"); 
    printf("4.  - Посмотреть инвентарь\n");
    printf("5.  - Положить предмет в слот\n");
    printf("6.  - Выбросить предмет\n");
    printf("7.  - Очистить мусор из инвентаря\n");
    printf("8.  - Найти предмет в инвентаре\n");
    printf("9.  - Записать состояние в дневник фермера\n");
    printf("10. - Анализ лога\n");
    printf("11. - Продать зарисованные карты\n");
    printf("12. - Отправится в приключение (Лес-кольцо)\n");
    printf("13. - Сохранить / Загрузить персонажа\n");
    printf("0.  - Выход\n");
    printf("\nВыбор: ");
}

// Для подменю "Управление временем"
void timeMenu(Player *p, GameTime *t)
{
    int choice;
    system("clear");
    do {
        printf("\n--- УПРАВЛЕНИЕ ВРЕМЕНЕМ ---\n");
        printf("1. - Посмотреть на часы\n");
        printf("2. - Пропустить время (Ждать)\n");
        printf("3. - Отдых (Лечь спать)\n");
        printf("0. - Назад в главное меню\n");
        printf("Выбор: ");

        choice = readInt();

        switch (choice) {
            case 0: system("clear"); break; // Выход в главное меню   
            case 1: system("clear"); showTime(t -> day, t -> hour); break;
            case 2: system("clear"); skipTime(t); break;
            case 3: 
                {
                    system("clear");
                    printf("Вы ложитесь спать...\n");
                    
                    t -> day += 1;
                    t -> hour = 8;
                    p -> hp = p -> max_hp;
                    p -> stamina = p -> max_stamina;
                    autosave(p, t);
                    printf("\nНаступило утро! День %d, время: %d:00\n", t -> day, t -> hour);
                    printf("Здоровье и выносливость полностью восстановлены!\n");
                } break;
            default: printf("Нет такого пункта.\n");
        }
    } while (choice != 0);
}

// Для подменю "Сохранить / загрузить персонажа"
void save_and_load_farmer(Player **player, GameTime *t)
{
    int choice;
    system("clear");

    do {
        printf("\n--- СОХРАНЕНИЕ / ЗАГРУЗКА ---\n");
        printf("1. Сохранить персонажа\n");
        printf("2. Загрузить персонажа\n");
        printf("0. Выход в главное меню\n");
        printf("Выбор: ");
        choice = readInt();

        switch (choice) {
            case 0: system("clear"); break;
            case 1: system("clear"); if (!playerExist(*player)) break;
                create_backup("save.txt");
                if (save_player(*player, t, "save.txt")) {
                    printf("Игра успешно сохранена в save.txt!\n");
                }
                break;
            case 2: system("clear");
                {
                    Player *loaded = load_player(t, "save.txt");
                    if (loaded != NULL) {
                        if (*player != NULL) {
                            free_player(*player);
                        }
                        *player = loaded;
                    }
                }
                break;
            default: system("clear"); printf("Нет такого пункта меню!\n"); break;
        }
    } while (choice != 0);
}