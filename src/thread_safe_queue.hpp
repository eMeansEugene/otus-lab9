//
// Created by evgen on 28.08.2026.
//
/**
 * @file thread_safe_queue.hpp
 * @brief Потокобезопасная очередь производитель-потребитель с сигналом завершения.
 */

#ifndef ASYNC_THREAD_SAFE_QUEUE_HPP
#define ASYNC_THREAD_SAFE_QUEUE_HPP
#include <condition_variable>
#include <mutex>
#include <queue>


/**
 * @brief Многопоточная очередь FIFO для передачи блоков воркерам.
 *
 * Один или несколько производителей кладут элементы через Push; несколько
 * потребителей разбирают их через Pop. Синхронизация — mutex + condition_variable.
 * Модель остановки — «дочерпать и выйти» (drain-then-exit): после Shutdown
 * потребители дообрабатывают остаток очереди и лишь затем завершаются.
 *
 * @tparam T Тип элемента; должен быть перемещаемым.
 */
template<typename T>
class ThreadSafeQueue {
public:
    /**
     * @brief Кладёт элемент в очередь и будит одного ожидающего потребителя.
     *
     * После Shutdown вызов игнорируется — элемент не добавляется.
     * @param item Элемент; принимается по значению и перемещается внутрь очереди.
     */
    void Push(T item);

    /**
     * @brief Извлекает элемент, блокируясь до его появления.
     *
     * Спит, пока очередь пуста и не выставлен флаг завершения. Возвращает false
     * только когда очередь пуста И вызван Shutdown — это сигнал потребителю
     * завершить цикл. Пока в очереди есть элементы, они отдаются даже после Shutdown.
     * @param[out] out Извлечённый элемент (валиден только при возврате true).
     * @return true — элемент получен; false — очередь исчерпана и закрыта.
     */
    bool Pop(T &out);

    /**
     * @brief Переводит очередь в состояние завершения и будит всех потребителей.
     *
     * Новые Push после вызова игнорируются. Каждый ожидающий потребитель
     * просыпается, дочерпывает остаток и выходит.
     */
    void Shutdown();

private:
    std::queue<T> queue_;
    std::mutex mutex_;
    std::condition_variable cv_;
    bool done_{false};
};

template<typename T>
void ThreadSafeQueue<T>::Push(T item) {
    std::lock_guard lock(mutex_);
    if (done_) return;
    queue_.push(std::move(item));
    cv_.notify_one();
}

template<typename T>
bool ThreadSafeQueue<T>::Pop(T &out) {
    std::unique_lock lock(mutex_);
    cv_.wait(lock, [&]() { return !queue_.empty() || done_; });
    if (!queue_.empty()) {
        out = std::move(queue_.front());
        queue_.pop();
        return true;
    }
    return false;
}

template<typename T>
void ThreadSafeQueue<T>::Shutdown() {
    std::lock_guard lock(mutex_);
    done_ = true;
    cv_.notify_all();
}


#endif //ASYNC_THREAD_SAFE_QUEUE_H
