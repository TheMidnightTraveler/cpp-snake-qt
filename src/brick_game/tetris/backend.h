/**
 * @file backend.h
 * @author jadapins
 * @date 2025
 *
 * Бэкенд игры тетрис
 *
 */

#ifndef BACKEND_H
#define BACKEND_H

#include <stdint.h>
#include <time.h>

#include "api.h"

#define FIELD_HEIGHT 20      /**< Высота игрового поля */
#define FIELD_WIDTH 10       /**< Ширина игрового поля */
#define SCORES_PER_LEVEL 600 /**< Кол-во очков для следующего уровень */
#define MAX_LEVEL 10         /**< Максимальный уровень */
/**
 * Перечисление для выбора режима отрисовки управляемого тетрамино
 *
 * @see tetro_draw_action
 */
typedef enum {
  REMOVE, /**< Стереть с поля тетрамино */
  ADD     /**< Отрисовать на поле тетрамино */
} TetroFieldAction;

/**
 * @brief Перечисление состояний конечного автомата
 *
 * Состояния, которые присваиваются @p AllGameInfo_t::state для фиксации
 * нынешнего состояния игры
 */
typedef enum {
  START,     /**< Состояние ожидание начала игры */
  SPAWN,     /**< Состояние создания тетрамино */
  MOVING,    /**< Состояние ожидания передвижения или поворота тетрамино */
  SHIFTING,  /**< Состояние смещения тетрамино вниз на одну клетку */
  ATTACHING, /**< Состояние столкновения тетрамино */
  PAUSED,    /**< Состояние паузы игры */
  GAMEOVER,  /**< Состояние проигрыша игры */
} FSM_t;

/**
 * @brief Возможные типы тетрамино
 */
typedef enum {
  I, /**< Прямое 4х1 */
  L, /**< L-образное */
  J, /**< J-образное */
  O, /**< Квадратное 2х2 */
  S, /**< S-образное */
  T, /**< Т-образное */
  Z  /**< Z-образное */
} TetrominoType_t;

/**
 * @brief Данные управляемого тетрамино
 */
typedef struct {
  int x;                /**< Координата по оси X */
  int y;                /**< Координата по оси Y */
  int** tetromino;      /**< Матрица, хранящая форму тетрамино */
  TetrominoType_t type; /**< Тип тетрамино */
} CurrentTetromino_t;

/**
 * @brief Данные для выбора создания нового тетрамино
 */
typedef struct {
  int current; /**< Индекс текущего типа тетрамино последовательности */
  TetrominoType_t sequence[7]; /**< Последовательность следующих тетрамино */
} TetrominoSequence_t;

/**
 * @brief Полный набор данных о состоянии игры
 *
 * Хранит в себе все данные необходимые для работы бэкенда, в отличии от @p
 * GameInfo_t, который хранит достаточно данных лишь для фронтенда
 */
typedef struct {
  GameInfo_t game_info;          /**< Данные, которые передаются фронтенду */
  CurrentTetromino_t cur_tetro;  /**< Данные о управляемом тетрамино */
  TetrominoSequence_t tetro_seq; /**< Данные о последующих тетрамино */
  clock_t prev_tick; /**< Время с момента последнего смещения тетрамино */
  FSM_t state;       /**< Текущее состояние конечного автомата состояний */
  double tick_time;  /**< Время, через которое будет происходить смещение */
} AllGameInfo_t;

/**
 * @brief Указатель на функцию действий игрока
 *
 * @param agi Полный набор данных, необходимый для внесения изменений в игры
 */
typedef void (*ActionFunc)(AllGameInfo_t* agi);

/** @brief Инициализирует начальные данные для @p AllGameInfo_t */
AllGameInfo_t* init_all_game_info();

/** @brief Инициализирует начальные данные для @p GameInfo_t */
GameInfo_t init_game_info();

/** @brief Инициализирует файл сохранения */
void init_save_file();

/** @brief Возвращает рекордный счет из файла сохранения */
int get_high_score_from_save();

CurrentTetromino_t init_curr_tetro(const TetrominoType_t type);

/** @brief Возвращает текущую @p AllGameInfo_t, если такая существует */
AllGameInfo_t* get_all_game_info(bool reset);

/** @brief Смещает управляемое тетрамино вниз на 1 клетку */
void shift(AllGameInfo_t* agi);

/**
 *  @brief Смещает управляемое тетрамино до конца вниз
 *
 *  Смещение происходит до столкновение с занятой клеткой или землей
 */
void move_down(AllGameInfo_t* agi);

/** @brief Смещает управляемое тетрамино вправо*/
void move_left(AllGameInfo_t* agi);

/** @brief Смещает управляемое тетрамино влево*/
void move_right(AllGameInfo_t* agi);

/**
 * @brief Создает тетрамино и добавляет его на поле
 *
 * @note Создание тетрамино происходит путем получения типа тетрамино из
 * последовательности @p TetrominoSequence_t
 */
void spawn(AllGameInfo_t* agi);

/**
 * @brief Переводит игру в состояние проигрыша
 *
 * @note В состоянии проигрыша игра так же ставиться на паузу, а игровое поле
 * очищается
 */

void game_over(AllGameInfo_t* agi);

/** @brief Освобождает динамическую память перед завершением*/
void terminate(AllGameInfo_t* agi);

/** @brief Переводит игру в состояние перед началом*/
void start_new_game(AllGameInfo_t* agi);

/** @brief Устанавливает и снимает состояние паузы*/
void pause_toggle(AllGameInfo_t* agi);

/** @brief Поворачивает управляемое тетрамино */
void rotate(AllGameInfo_t* agi);

/**
 * @brief Поворачивает управляемое тетрамино по часовой стрелке
 *
 * Данная функция вызывается при неудачной попытке повернуть тетрамино против
 * часовой стрелки @p rotate_counter, чтобы вернуть тетрамино в изначальное
 * положение
 */
void rotate_clockwise(CurrentTetromino_t* tetro);

/** @brief Поворачивает управляемое тетрамино против часовой стрелки*/
void rotate_counter(CurrentTetromino_t* tetro);

/**
 * @brief Поворачивает I-образное тетрамино
 *
 * Нужна, т.к. у I-образного тетрамино только 2 положения
 */
void toggle_rotation_I(CurrentTetromino_t* tetro);

/**
 * @brief Поворачивает Z и S образные тетрамино
 *
 * Нужна, т.к. у Z и S образных тетрамино только 2 положения
 */
void toggle_rotation_ZS(CurrentTetromino_t* tetro);

/** @brief Обрабатывает случай присоединения клеток*/
void attaching(AllGameInfo_t* agi);

/** @brief Обновляет текущий счет */
void update_score(AllGameInfo_t* agi, const int cleaned_lines);

/** @brief Создает новую последовательность тетрамино */
void make_new_tetrominoes_seq(TetrominoSequence_t* next_tetrominoes);

/** @brief Возвращает следующую тетрамино из последовательности */
TetrominoType_t get_next_tetromino_type(TetrominoSequence_t* next_tetrominoes);

/**
 * @brief Создает тетрамино из данного типа
 *
 * @param type Тип создаваемого тетрамино
 * @return Матрица 4х4, хранящая клетки тетрамино
 */
int** create_tetromino(const TetrominoType_t* type);

/**
 * @brief Копирует матрицу 3х3 в правый нижний угол матрицы 4х4
 *
 * J, L и Т образные тетрамино вращаются вокруг клетки [2, 2] и занимают только
 * правую нижнюю часть размером 3x3. Поэтому для упрощения вычисления положения
 * данных тетрамино, поворот осуществляется в другой матрице 3х3, которая позже
 * копируется данной функцией обратно в управляемый тетрамино @p CurrentTetro_t
 *
 * @param to Управляемое тетрамино, в которую будет скопирована @p from
 * @param from Матрица, в которой был осуществлен поворот управляемого тетрамино
 */
void copy_3x3_to_tetro(CurrentTetromino_t* to, int from[3][3]);

/** @brief Очищает матрицу тетрамино*/
void clean_tetromino(CurrentTetromino_t* tetro);

/** @brief Освобождает память матрицы */
void free_tetromino(int** tetromino);

/**
 *  @brief Создает матрицу для отрисовки следующего тетрамино
 *
 * Создает матрицу 4х4, которая будет использоваться для отображения в отдельном
 * поле. Необходима, т.к. матрицы тетрамино, которыми управляет игрок,
 * расположены не так же, как и матрица следующего тетрамино.
 *
 * @param tetro Матрица тетрамино
 * @param type Тип тетрамино
 *
 * @return Матрица следующего тетрамино, которая используется для отрисовки
 * интерфейсе
 */
int** tetro_to_next(int** tetro, const TetrominoType_t* type);

/** @brief Создает матрицу игрового поля */
int** create_field();

/** @brief Заполняет матрицу игрового поля нулями*/
void clean_field(int** field);

/** @brief Освобождает память матрицы игрового поля */
void free_field(int** field);

/**
 * @brief Делает проверку на столкновение с занятой клеткой или землей
 *
 * Проверяет накладываются ли заполненные клетки @p tetro и @p field или вышли
 * ли заполненные клетки @p tetro за пределы игрового поля
 *
 * @param field Матрица игрового поля
 * @param tetro Данные управляемого игроком тетрамино
 *
 * @return true - произошло столкновение, false - столкновения не было
 */
bool collision_check(int** field, const CurrentTetromino_t* tetro);

/**
 * @brief Проверяет столкновение с границами игрового поля
 *
 * @param dx Индекс проверяемой клетки по оси Х
 * @param dy Индекс проверяемой клетки по оси Y
 * @param tetro Данные управляемого игроком тетрамино
 *
 * @return true - произошло столкновение, false - столкновения не было
 */
bool frame_collision(const int* dx, const int* dy,
                     const CurrentTetromino_t* tetro);

/**
 * @brief Проверяет столкновение с занятыми клетками игрового поля
 *
 * @param dx Индекс проверяемой клетки по оси Х
 * @param dy Индекс проверяемой клетки по оси Y
 * @param tetro Данные управляемого игроком тетрамино
 *
 * @return true - произошло столкновение, false - столкновения не было
 */
bool cell_collision(const int* dx, const int* dy,
                    const CurrentTetromino_t* tetro, int** field);

/**
 * @brief Добавляет/удаляет текущее тетрамино с игрового поля
 *
 * @param agi Данные об игре
 * @param action Действие, на основе которое текущее тетрамино либо добавляется,
 * либо удаляется
 */
void tetro_field_action(AllGameInfo_t* agi, TetroFieldAction action);

/**
 * @brief Проверят вхождение клетки в игровое поле
 *
 * @param x Координата проверяемой клетки по оси Х
 * @param y Координата проверяемой клетки по оси Y
 */
bool valid_index(const int x, const int y);

#endif  // BACKEND_H
