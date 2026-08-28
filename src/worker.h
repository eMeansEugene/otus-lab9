//
// Created by evgen on 28.08.2026.
//
/**
 * @file worker.h
 * @brief Тела фоновых потоков: вывод блоков в консоль и в файлы.
 */

#ifndef ASYNC_WORKER_H
#define ASYNC_WORKER_H
#include "block.h"
#include "thread_safe_queue.hpp"

/**
 * @brief Цикл потока-логгера: извлекает блоки из очереди и печатает в stdout.
 * @param queue Общая очередь блоков; цикл завершается при её закрытии.
 */
void log_loop(ThreadSafeQueue<Block>& queue);

/**
 * @brief Цикл файлового потока: извлекает блоки и записывает каждый в отдельный файл.
 *
 * Имя файла — bulk<block_time>_th<worker_num>_<seq>, где seq — общий атомарный
 * счётчик, гарантирующий уникальность имён между потоками и в пределах одной секунды.
 * Два таких потока разбирают одну очередь параллельно.
 * @param queue Общая файловая очередь блоков.
 * @param worker_num Номер потока (1 или 2), попадающий в имя файла.
 */
void file_loop(ThreadSafeQueue<Block>& queue, int worker_num);
#endif //ASYNC_WORKER_H