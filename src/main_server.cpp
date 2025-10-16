#include "student.h"
#include <vector>
#include <set>
#include <iostream>
#include <zmq.hpp>
#include <thread>
#include <chrono>

// Объявление функции из parser.cpp
std::vector<Student> parseStudentFile(const std::string& filename);

void runServer() {
    zmq::context_t ctx(1);
    zmq::socket_t publisher(ctx, ZMQ_PUB);
    publisher.bind("tcp://*:5555");

    std::this_thread::sleep_for(std::chrono::milliseconds(500));

    auto list1 = parseStudentFile("data/student_file_1.txt");
    auto list2 = parseStudentFile("data/student_file_2.txt");

    std::set<Student> uniqueStudents;
    for (auto& s : list1) uniqueStudents.insert(s);
    for (auto& s : list2) uniqueStudents.insert(s);

    for (const auto& s : uniqueStudents) {
        std::string msg = s.name + " | " + s.birth_date;
        zmq::message_t message(msg.size());
        memcpy(message.data(), msg.data(), msg.size());
        publisher.send(message, zmq::send_flags::none);
        std::cout << "Отправлено: " << msg << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    publisher.send(zmq::message_t("END"), zmq::send_flags::none);
    std::cout << "Сервер завершил отправку." << std::endl;
}

int main() {
    std::cout << "Запуск сервера..." << std::endl;
    runServer();
    return 0;
}