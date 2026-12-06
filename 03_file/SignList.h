#pragma once

#include "Sign.h"

#include <cstddef>
#include <iosfwd>
#include <memory>
#include <string>

class SignList {
public:
    SignList() = default;
    SignList(const SignList&) = delete;
    SignList& operator=(const SignList&) = delete;

    std::size_t size() const;
    void insert(std::size_t position, const SIGN& person);
    void edit(std::size_t position, const SIGN& person);
    void erase(std::size_t position);
    void print(std::ostream& output, const std::string& zodiac = {}) const;

private:
    void ensureCapacity();
    void checkPosition(std::size_t position) const;

    std::unique_ptr<SIGN[]> records_;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;
};
