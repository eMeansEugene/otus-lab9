//
// Created by evgen on 28.08.2026.
//
/**
 * @file block.h
 * @brief Готовый блок команд — единица передачи между потоком-производителем
 *        (Accumulator через QueuePublisher) и потоками-потребителями (воркерами).
 */

#ifndef ASYNC_BLOCK_H
#define ASYNC_BLOCK_H
#include <string>
#include <vector>


/**
 * @brief Сформированный блок команд, готовый к выводу.
 *
 * Владеет собственной копией команд: помещается в очередь и переживает
 * разрушение контекста, из которого был получен.
 */
struct Block {
    std::vector<std::string> commands;  ///< Команды блока в порядке поступления.
    time_t block_time;                  ///< Время получения первой команды блока (unix timestamp).
};


#endif //ASYNC_BLOCK_H