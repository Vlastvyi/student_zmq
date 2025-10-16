#include "student.h"
#include <fstream>
#include <sstream>
#include <vector>
#include <iostream>
#include <regex>

std::ostream& operator<<(std::ostream& os, const Student& s) {
    os << s.id << " " << s.name << " " << s.birth_date;
    return os;
}

bool isValidDate(const std::string& date) {
    std::regex datePattern(R"(^(\d{1,2})\.(\d{1,2})\.(\d{4})$)");
    std::smatch matches;
    if (!std::regex_match(date, matches, datePattern)) return false;

    int day = std::stoi(matches[1]);
    int month = std::stoi(matches[2]);
    int year = std::stoi(matches[3]);

    if (year < 1900 || year > 2025) return false;
    if (month < 1 || month > 12) return false;
    if (day < 1 || day > 31) return false;

    // Простая проверка дней в месяце
    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (year % 4 == 0 && month == 2) {
        if (day > 29) return false;
    } else if (day > daysInMonth[month - 1]) {
        return false;
    }

    return true;
}

std::vector<Student> parseStudentFile(const std::string& filename) {
    std::vector<Student> students;
    std::ifstream file(filename);
    std::string line;

    if (!file.is_open()) {
        std::cerr << "Не удалось открыть файл: " << filename << std::endl;
        return students;
    }

    while (std::getline(file, line)) {
        if (line.empty()) continue;

        std::istringstream iss(line);
        Student s;
        if (!(iss >> s.id)) continue;

        std::string part;
        std::vector<std::string> nameParts;
        while (iss >> part) {
            if (std::regex_match(part, std::regex(R"(^\d{1,2}\.\d{1,2}\.\d{4}$)"))) {
                s.birth_date = part;
                break;
            }
            nameParts.push_back(part);
        }

        if (nameParts.empty() || s.birth_date.empty()) continue;

        s.name = "";
        for (size_t i = 0; i < nameParts.size(); ++i) {
            if (i > 0) s.name += " ";
            s.name += nameParts[i];
        }

        if (isValidDate(s.birth_date)) {
            students.push_back(s);
        } else {
            std::cout << "Пропущен студент с некорректной датой: " << s.name << " (" << s.birth_date << ")" << std::endl;
        }
    }
    return students;
}