#include "async.h"
#include <thread>
#include <string>

int main() {
    async::handle_t h1 = async::connect(3);
    async::handle_t h2 = async::connect(2);

    async::receive(h1, "1\n2\n3\n", 6);

    async::receive(h2, "cmd1\ncm", 7);
    async::receive(h2, "d2\n", 3);

    // динамический блок через один контекст
    async::receive(h1, "{\na\nb\n", 6);
    async::receive(h1, "c\n}\n", 4);

    async::receive(h1, "tail", 4);

    async::disconnect(h1);
    async::disconnect(h2);


    // каждый поток — свой контекст, свой connect/receive/disconnect
    auto worker = [](int id){
        auto h = async::connect(3);
        for (int i = 0; i < 10000; ++i) {
            std::string c = "t" + std::to_string(id) + "cmd" + std::to_string(i) + "\n";
            async::receive(h, c.data(), c.size());
        }
        async::disconnect(h);
    };
    std::thread a(worker, 1), b(worker, 2), c(worker, 3);
    a.join(); b.join(); c.join();

    return 0;
}
