//
// Created by evgen on 28.08.2026.
//

#include "async.h"

#include "accumulator.h"
#include "queue_publisher.h"
#include "worker_system.hpp"

namespace async {
    struct Context {
        Accumulator accumulator;
        std::string pending_line;
    };

    handle_t connect(const std::size_t bulk_size) {
        auto& ws = WorkerSystem::Instance();// ← первый connect поднимает потоки
        auto* ctx = new Context{ Accumulator(bulk_size), "" };
        ctx->accumulator.AddObserver(
            std::make_shared<QueuePublisher>(ws.LogQueue(), ws.FileQueue()));
        return ctx;
    }

    void receive(handle_t ctx, const char *data, const std::size_t size) {
        for (std::size_t i = 0; i < size; ++i) {
            if (data[i] == '\n') {
                ctx->accumulator.ProcessCommand(ctx->pending_line);
                ctx->pending_line.clear();
            } else {
                ctx->pending_line += data[i];
            }
        }
    }

    void disconnect(handle_t ctx) {
        if (!ctx->pending_line.empty()) {
            ctx->accumulator.ProcessCommand(ctx->pending_line);
        }
        ctx->accumulator.HandleEof();
        delete ctx;
    }

}