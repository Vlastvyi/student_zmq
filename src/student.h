#pragma once
#include <string>
#include <iostream>

struct Student {
    int id;
    std::string name;
    std::string birth_date;

    bool operator<(const Student& other) const {
        return name < other.name;
    }

    bool operator==(const Student& other) const {
        return name == other.name && birth_date == other.birth_date;
    }
};

// Обязательно определить operator<< здесь или в .cpp
std::ostream& operator<<(std::ostream& os, const Student& s);