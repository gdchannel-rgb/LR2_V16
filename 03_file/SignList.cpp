#include "SignList.h"

#include <algorithm>
#include <numeric>
#include <ostream>
#include <stdexcept>
#include <tuple>

namespace {
auto dateKey(const SIGN& person) {
    const auto& date = person.getBirthday();
    return std::make_tuple(date[2], date[1], date[0]);
}
}

std::size_t SignList::size() const { return size_; }

void SignList::ensureCapacity() {
    if (size_ < capacity_) {
        return;
    }
    const std::size_t newCapacity = capacity_ == 0 ? 1 : capacity_ * 2;
    auto expanded = std::make_unique<SIGN[]>(newCapacity);
    for (std::size_t index = 0; index < size_; ++index) {
        expanded[index].swap(records_[index]);
    }
    records_ = std::move(expanded);
    capacity_ = newCapacity;
}

void SignList::checkPosition(std::size_t position) const {
    if (position == 0 || position > size_) {
        throw std::out_of_range("Записи с таким номером нет.");
    }
}

void SignList::insert(std::size_t position, const SIGN& person) {
    if (position == 0 || position > size_ + 1) {
        throw std::out_of_range("Позиция вставки вне допустимого диапазона.");
    }
    SIGN copy(person);
    ensureCapacity();
    for (std::size_t index = size_; index >= position; --index) {
        records_[index].swap(records_[index - 1]);
    }
    records_[position - 1].swap(copy);
    ++size_;
}

void SignList::edit(std::size_t position, const SIGN& person) {
    checkPosition(position);
    SIGN copy(person);
    records_[position - 1].swap(copy);
}

void SignList::erase(std::size_t position) {
    checkPosition(position);
    SIGN empty;
    records_[position - 1].swap(empty);
    for (std::size_t index = position; index < size_; ++index) {
        records_[index - 1].swap(records_[index]);
    }
    --size_;
}

void SignList::print(std::ostream& output, const std::string& zodiac) const {
    if (size_ == 0 && zodiac.empty()) {
        output << "Список пуст.\n";
        return;
    }
    auto order = std::make_unique<std::size_t[]>(size_);
    std::iota(order.get(), order.get() + size_, std::size_t{0});
    std::sort(order.get(), order.get() + size_, [this](std::size_t left, std::size_t right) {
        return std::make_tuple(dateKey(records_[left]), left)
             < std::make_tuple(dateKey(records_[right]), right);
    });

    bool found = false;
    for (std::size_t index = 0; index < size_; ++index) {
        const auto position = order[index];
        const auto& person = records_[position];
        if (zodiac.empty() || person.getZodiac() == zodiac) {
            output << position + 1 << ". " << person << '\n';
            found = true;
        }
    }
    if (!found) {
        output << "Люди с таким знаком зодиака не найдены.\n";
    }
}
