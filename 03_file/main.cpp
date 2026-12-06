#include "SignList.h"
#include "TextProcessing.h"

#ifdef _WIN32
#include <windows.h>
#endif

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {
struct EndOfInput {};

std::string readLine(const char* prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
        throw EndOfInput{};
    }
    return line;
}

int readNumber(const char* prompt) {
    std::istringstream input(readLine(prompt));
    int value;
    std::string extra;
    if (!(input >> value) || input >> extra || value < 0) {
        throw std::invalid_argument("Введите целое неотрицательное число.");
    }
    return value;
}

SIGN readPerson() {
    std::istringstream input(readLine("Фамилия имя знак день месяц год: "));
    SIGN person;
    std::string extra;
    if (!(input >> person) || input >> extra) {
        throw std::invalid_argument("Введите ровно шесть полей записи.");
    }
    return person;
}
}

int main() {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif

    SignList people;

    while (true) {
        try {
            std::cout << "\n1. Добавить\n2. Изменить\n3. Удалить\n"
                         "4. Показать по датам рождения\n5. Поиск по знаку\n"
                         "6. Обработать текстовый файл\n0. Выйти\n";
            switch (readNumber("Команда: ")) {
            case 0:
                return 0;
            case 1: {
                std::cout << "Позиции для вставки: 1–" << people.size() + 1 << '\n';
                const auto position = readNumber("Позиция: ");
                people.insert(position, readPerson());
                break;
            }
            case 2: {
                people.print(std::cout);
                const auto position = readNumber("Номер записи: ");
                people.edit(position, readPerson());
                break;
            }
            case 3:
                people.print(std::cout);
                people.erase(readNumber("Номер записи: "));
                break;
            case 4:
                people.print(std::cout);
                break;
            case 5: {
                std::istringstream input(readLine("Знак зодиака: "));
                std::string zodiac, extra;
                if (!(input >> zodiac) || input >> extra) {
                    throw std::invalid_argument("Введите название знака одним словом.");
                }
                people.print(std::cout, zodiac);
                break;
            }
            case 6: {
                const auto path = readLine("Путь к текстовому файлу: ");
                printSentences(std::filesystem::u8path(path), std::cout);
                break;
            }
            default:
                std::cout << "Неизвестная команда.\n";
            }
        } catch (const EndOfInput&) {
            return 0;
        } catch (const std::exception& error) {
            std::cout << "Ошибка: " << error.what() << '\n';
        }
    }
}
