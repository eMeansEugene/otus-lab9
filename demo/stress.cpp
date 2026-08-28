//
// Created by evgen on 28.08.2026.
//
#include "async.h"
#include <string>

int main() {
    constexpr int N = 100000;           // объём

    auto h = async::connect(3);
    for (int i = 0; i < N; ++i) {
        std::string cmd = "cmd" + std::to_string(i) + "\n";
        async::receive(h, cmd.data(), cmd.size());
    }
    async::disconnect(h);
    return 0;
}
