#include <locale.h>
#include <ncurses.h>
#include <stdlib.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>

#include "../../brick_game/tetris/api.h"

#define KEY_START 's'    /**< Запуск */
#define KEY_PAUSE 'p'    /**< Пауза */
#define KEY_TERMINATE 27 /**< Escape */
#define KEY_ACTION ' '   /**< Пробел */

/**
 * @brief Ширина отрисовки игрового поля
 *
 * Значение равно 32, т.к. для одной клетки используются три символа (3х10=30) и
 * еще два символа для отрисовки границ поля
 */
#define GAME_FIELD_WIDTH 32

/**
 * @brief Ширина отрисовки всей игры
 *
 * К игровому полю добавляется поле для статистики в 20 символов
 */
#define WINDOW_WIDTH GAME_FIELD_WIDTH + 20

/**
 * @brief Высота отрисовки всей игры
 *
 * Значение получается из высоты игрового поля (20: от 0 до 19) и еще 2 символов
 * границы игрового поля -> 19+2=21
 */
#define WINDOW_HEIGHT 21

/**
 * @brief Структура координат точки
 */
typedef struct {
  int x, y;
} Point_t;

/**
 * @brief Отрисовывает весь игровой интерфейс
 */
void print_ui(WINDOW** buf, GameInfo_t* game_info);

void draw_stats(WINDOW** buf, const GameInfo_t* game_info);

/**
 * @brief Отрисовывает поле рекорда
 */
void draw_max(WINDOW* win, const GameInfo_t* gi);

/**
 * @brief Отрисовывает текущий счет
 */
void draw_current(WINDOW* win, const GameInfo_t* gi);

/**
 * @brief Отрисовывает текущий уровень
 */
void draw_level(WINDOW* win, const GameInfo_t* gi);

/**
 * @brief Отрисовывает текущую скорость
 */
void draw_speed(WINDOW* win, const GameInfo_t* gi);

/**
 * @brief Отрисовывает следующее тетрамино
 */
void draw_next(WINDOW* win, const GameInfo_t* gi);

/**
 * @brief Заполняет поле статистики
 *
 * Заполняет поля статистки, добавляя нули перед первой значимой цифрой
 */
void fill_stat_field(WINDOW* win, int stat, const int y);

/**
 * @brief Отрисовывает прямоугольник
 */
void wprint_rectangle(WINDOW* win, const Point_t* top_left,
                      const Point_t* bottom_right);

/**
 * @brief Отрисовывает горизонтальную линию
 */
void wprint_hline(WINDOW* win, const int length);

/**
 * @brief Преобразовывает нажатие клавиши в действие
 */
UserAction_t get_user_action(int* c);

/**
 * @brief Основной игровой цикл
 */
void game_loop();
