/**
 * @file api.h
 * @author jadapins
 * @date 2025
 *
 * Интерфейс взаимодействия фронтенда и бэкенда
 *
 */

#ifndef API_H
#define API_H

/**
 * Используется для отделение паузы во время игры и паузы во время проигрыша
 *
 * @note TODO: Удалить и в \p frontend.c в 38 строке добавить в проверку
 * состояние игры, вместо проверки паузы на значение 1 или 2
 */
#define GAME_OVER 2

#include <stdbool.h>
#include "../../include/game_types.h"

/**
 * @brief Обрабатывает действия игрока
 *
 * На основе действий игрока и состоянии игры вызывает функцию бэкенда
 *
 * @param[in] action Действие игрока
 * @param[in] hold Зажал ли игрок кнопку
 *
 * @note При отсутствии действий игрока возвращает @p UserAction_t::Up
 * @see UserAction_t
 */
void userInput(UserAction_t action, bool hold);

/**
 * @brief Обновляет данные о нынешнем состоянии игры
 *
 * Обращается к бэкенду для получения актуальной информации игры
 *
 * @return Структуру \p GameInfo_t , которая содержит данные о нынешнем
 * состоянии игры
 */
GameInfo_t updateCurrentState();
#endif  // API_H
