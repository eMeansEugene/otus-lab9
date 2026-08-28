//
// Created by evgen on 28.08.2026.
//

/**
 * @file queue_publisher.h
 * @brief Наблюдатель, публикующий готовые блоки в очереди воркеров.
 */

#ifndef ASYNC_QUEUE_PUBLISHER_H
#define ASYNC_QUEUE_PUBLISHER_H
#include "block.h"
#include "i_observer.h"
#include "thread_safe_queue.hpp"

/**
 * @brief Реализация IObserver, направляющая блоки в очереди вывода.
 *
 * Заменяет прямой вывод из лабы 7: вместо печати/записи кладёт блок
 * одновременно в лог-очередь и файловую очередь. Не имеет изменяемого
 * состояния (только ссылки на потокобезопасные очереди), поэтому один
 * экземпляр безопасно использовать из нескольких контекстов параллельно.
 */
class QueuePublisher : public IObserver {
public:
    /**
     * @brief Связывает наблюдателя с очередями вывода.
     * @param log_q Очередь для потока-логгера.
     * @param file_q Очередь для файловых потоков.
     */
    QueuePublisher(ThreadSafeQueue<Block>& log_q, ThreadSafeQueue<Block>& file_q);

    /**
     * @brief Публикует готовый блок в обе очереди (лог и файл).
     * @param commands Команды блока.
     * @param block_time Время получения первой команды блока.
     */
    void OnBlockComplete(const std::vector<std::string>& commands, time_t block_time) override;
private:
    ThreadSafeQueue<Block>& log_q_;
    ThreadSafeQueue<Block>& file_q_;
};

#endif //ASYNC_QUEUE_PUBLISHER_H