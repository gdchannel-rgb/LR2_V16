#include "Sign.h"

#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <utility>

SIGN::SIGN() {
    std::clog << "[SIGN] Конструктор без параметров\n";
}

SIGN::SIGN(std::string surname, std::string name, std::string zodiac,
           int day, int month, int year)
    : surname_(std::move(surname)), name_(std::move(name)),
      zodiac_(std::move(zodiac)) {
    setBirthday(day, month, year);
    std::clog << "[SIGN] Конструктор с параметрами\n";
}

SIGN::SIGN(const SIGN& other)
    : surname_(other.surname_), name_(other.name_), zodiac_(other.zodiac_),
      birthday_{other.birthday_[0], other.birthday_[1], other.birthday_[2]} {
    std::clog << "[SIGN] Конструктор копирования\n";
}

SIGN::~SIGN() {
    std::clog << "[SIGN] Деструктор\n";
}

const std::string& SIGN::getSurname() const { return surname_; }
const std::string& SIGN::getName() const { return name_; }
const std::string& SIGN::getZodiac() const { return zodiac_; }
const int (&SIGN::getBirthday() const)[3] { return birthday_; }

void SIGN::setSurname(std::string surname) { surname_ = std::move(surname); }
void SIGN::setName(std::string name) { name_ = std::move(name); }
void SIGN::setZodiac(std::string zodiac) { zodiac_ = std::move(zodiac); }

void SIGN::setBirthday(int day, int month, int year) {
    if (year < 1 || year > 9999 || month < 1 || month > 12) {
        throw std::invalid_argument("Некорректный месяц или год рождения.");
    }

    const int monthLengths[]{31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    const bool leapYear = year % 400 == 0 || (year % 4 == 0 && year % 100 != 0);
    const int maxDay = monthLengths[month - 1] + (month == 2 && leapYear);
    if (day < 1 || day > maxDay) {
        throw std::invalid_argument("Некорректный день рождения.");
    }

    birthday_[0] = day;
    birthday_[1] = month;
    birthday_[2] = year;
}

void SIGN::swap(SIGN& other) noexcept {
    surname_.swap(other.surname_);
    name_.swap(other.name_);
    zodiac_.swap(other.zodiac_);
    std::swap(birthday_, other.birthday_);
}

std::istream& operator>>(std::istream& input, SIGN& person) {
    std::string surname, name, zodiac;
    int day, month, year;
    if (input >> surname >> name >> zodiac >> day >> month >> year) {
        SIGN parsed(std::move(surname), std::move(name), std::move(zodiac),
                    day, month, year);
        person.swap(parsed);
    }
    return input;
}

std::ostream& operator<<(std::ostream& output, const SIGN& person) {
    const auto& date = person.getBirthday();
    output << person.getSurname() << ' ' << person.getName()
           << " | " << person.getZodiac() << " | ";
    const char previousFill = output.fill('0');
    output << std::setw(2) << date[0] << '.' << std::setw(2) << date[1]
           << '.' << std::setw(4) << date[2];
    output.fill(previousFill);
    return output;
}
