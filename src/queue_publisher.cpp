//
// Created by evgen on 28.08.2026.
//

#include "queue_publisher.h"

QueuePublisher::QueuePublisher(ThreadSafeQueue<Block> &log_q, ThreadSafeQueue<Block> &file_q) : log_q_(log_q),
    file_q_(file_q) {
}

void QueuePublisher::OnBlockComplete(const std::vector<std::string> &commands, const time_t block_time) {
    Block block {commands, block_time};
    log_q_.Push(block);
    file_q_.Push(std::move(block));
}
