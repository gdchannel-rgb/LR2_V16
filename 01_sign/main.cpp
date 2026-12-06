#include "Sign.h"

#include <exception>
#ifdef _WIN32
#include <windows.h>
#endif

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

int main() {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif

    try {
        SIGN person;
        std::cout << "Введите фамилию, имя, знак, день, месяц и год через пробел:\n";
        std::string line;
        if (!std::getline(std::cin, line)) {
            return 0;
        }
        std::istringstream input(line);
        std::string extra;
        if (!(input >> person) || input >> extra) {
            throw std::invalid_argument("Введите ровно шесть полей записи.");
        }
        const SIGN copy(person);
        std::cout << copy << '\n';
    } catch (const std::exception& error) {
        std::cerr << "Ошибка: " << error.what() << '\n';
        return 1;
    }
}
