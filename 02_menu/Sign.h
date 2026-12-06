#pragma once

#include <iosfwd>
#include <string>

class SIGN {
public:
    SIGN();
    SIGN(std::string surname, std::string name, std::string zodiac,
         int day, int month, int year);
    SIGN(const SIGN& other);
    SIGN& operator=(const SIGN&) = default;
    ~SIGN();

    const std::string& getSurname() const;
    const std::string& getName() const;
    const std::string& getZodiac() const;
    const int (&getBirthday() const)[3];

    void setSurname(std::string surname);
    void setName(std::string name);
    void setZodiac(std::string zodiac);
    void setBirthday(int day, int month, int year);
    void swap(SIGN& other) noexcept;

private:
    std::string surname_;
    std::string name_;
    std::string zodiac_;
    int birthday_[3]{1, 1, 1};
};

std::istream& operator>>(std::istream& input, SIGN& person);
std::ostream& operator<<(std::ostream& output, const SIGN& person);
