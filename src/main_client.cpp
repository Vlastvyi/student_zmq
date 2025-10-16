#include "student.h"
#include <vector>
#include <iostream>
#include <zmq.hpp>
#include <algorithm>
#include <string>

int main() {
    std::cout << "Запуск клиента..." << std::endl;
    zmq::context_t ctx(1);
    zmq::socket_t subscriber(ctx, ZMQ_SUB);
    subscriber.connect("tcp://localhost:5555");
    subscriber.setsockopt(ZMQ_SUBSCRIBE, "", 0); // старый стиль

    std::vector<Student> received;
    while (true) {
        zmq::message_t message;
        bool result = subscriber.recv(&message); // старый стиль
        if (!result) break;

        std::string msg(static_cast<char*>(message.data()), message.size());
        if (msg == "END") break;

        size_t pos = msg.find(" | ");
        if (pos != std::string::npos) {
            Student s;
            s.name = msg.substr(0, pos);
            s.birth_date = msg.substr(pos + 3);
            s.id = 0;
            received.push_back(s);
        }
    }

    std::sort(received.begin(), received.end());

    std::cout << "\n Отсортированный список студентов:\n";
    for (const auto& s : received) {
        std::cout << "• " << s.name << " (" << s.birth_date << ")" << std::endl;
    }

    return 0;
}