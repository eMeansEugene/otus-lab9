//
// Created by evgen on 28.08.2026.
//

#include "worker.h"

#include <atomic>
#include <fstream>
#include <iostream>

// worker.cpp
namespace {
    std::atomic<size_t> g_file_seq{0};

    std::string format_block(const Block& b) {
        auto res = std::string("bulk: ");
        for (size_t i = 0; i < b.commands.size(); ++i) {
            if (i != 0) res += ", ";
            res += b.commands[i];
        }
        return res;
    }
    std::string make_filename(const time_t t, const int worker_no) {
        return "bulk" + std::to_string(t)
             + "_th" + std::to_string(worker_no)
             + "_"   + std::to_string(g_file_seq.fetch_add(1))
             + ".log";
    }
}

void log_loop(ThreadSafeQueue<Block>& queue) {
    Block b;
    while (queue.Pop(b))
        std::cout << format_block(b) << "\n";
}

void file_loop(ThreadSafeQueue<Block>& queue, const int worker_num) {
    Block b;
    while (queue.Pop(b)) {
        std::ofstream out(make_filename(b.block_time, worker_num));
        out << format_block(b) << "\n";
    }
}
