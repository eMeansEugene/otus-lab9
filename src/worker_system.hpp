//
// Created by evgen on 28.08.2026.
//
/**
 * @file worker_system.hpp
 * @brief Владелец фоновых потоков и очередей вывода на весь процесс.
 */
#ifndef ASYNC_WORKER_SYSTEM_HPP
#define ASYNC_WORKER_SYSTEM_HPP
#include <thread>

#include "thread_safe_queue.hpp"
#include "worker.h"
#include "block.h"



/**
 * @brief Синглтон, поднимающий три фоновых потока (log, file1, file2) и владеющий
 *        их очередями.
 *
 * Создаётся лениво при первом обращении (первый connect) и живёт до завершения
 * процесса. В деструкторе закрывает очереди и присоединяет потоки, гарантируя,
 * что накопленные блоки будут дописаны (drain-then-exit). Порядок членов —
 * очереди раньше потоков — обеспечивает, что очереди переживают воркеров.
 */
class WorkerSystem {
public:
    /**
     * @brief Возвращает единственный экземпляр, создавая его при первом вызове.
     * @return Ссылка на глобальную систему воркеров.
     */
    static WorkerSystem& Instance() {
        static WorkerSystem sys;
        return sys;
    }
    ThreadSafeQueue<Block>& LogQueue()  { return log_q_;  } /// @brief Очередь потока-логгера.
    ThreadSafeQueue<Block>& FileQueue() { return file_q_; } /// @brief Общая очередь файловых потоков.

private:
    WorkerSystem() {
        log_t_ = std::thread(log_loop,  std::ref(log_q_));
        file1_ = std::thread(file_loop, std::ref(file_q_), 1);
        file2_ = std::thread(file_loop, std::ref(file_q_), 2);
    }
    ~WorkerSystem() {
        log_q_.Shutdown();  file_q_.Shutdown();
        log_t_.join(); file1_.join(); file2_.join();
    }

    ThreadSafeQueue<Block> log_q_;
    ThreadSafeQueue<Block> file_q_;
    std::thread log_t_, file1_, file2_;
};
#endif //ASYNC_WORKER_SYSTEM_HPP