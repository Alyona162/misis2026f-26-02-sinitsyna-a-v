#include "stacka.hpp"

#include <algorithm>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <utility>

namespace {
     constexpr std::size_t max_capacity = static_cast<std::size_t>(std::numeric_limits<std::ptrdiff_t>::max()) / sizeof(int64_t);

}
stacka::stacka() = default;

stacka::stacka(const stacka& src) {
    if (src.is_empty()) {
        return;
    }
    data_ = new int64_t[src.size_];
    std::copy_n(src.data_, src.size_, data_);
    size_ = src.size_;
    capacity_ = src.capacity_;
}

stacka::~stacka() {
    clear();
}

stacka& stacka::operator=(const stacka& src) {
    if (this != &src) {
        stacka copy(src);
        std::swap(data_, copy.data_);
        std::swap(size_, copy.size_);
        std::swap(capacity_, copy.capacity_);
    }
    return *this;
}

bool stacka::is_empty() const noexcept {
    return size_==0;
}

void stacka::pop() noexcept {
    if (!is_empty()) {
        size_ -= 1;
    }
}

void stacka::push(const int64_t& val) {
    const int64_t value = val;
    if (size_ == capacity_) {
        if (capacity_ == max_capacity) {
            throw std::length_error("stacka capacity full");
        }

        const auto growth = std::max(capacity_, std::size_t{ 1 });
        const auto new_capacity = capacity_ + std::min(growth, max_capacity - capacity_);
        auto* new_data = new int64_t[new_capacity];


        if (!is_empty()) {
            std::copy_n(data_, size_, new_data);
        }
        delete[] data_;
        data_ = new_data;
        capacity_ = new_capacity;
    }
    data_[size_] = value;
    size_ += 1;
}

int64_t& stacka::top() {
    if (is_empty()) {
        throw std::out_of_range("stacka is empty");
    }
    return data_[size_ - 1];
}

const int64_t& stacka::top() const {
    if (is_empty()) {
        throw std::out_of_range("stacka is empty");
    }

    return data_[size_ - 1];
}

void stacka::clear() noexcept {
    delete[] data_;
    data_ = nullptr;
    size_ = 0;
    capacity_ = 0;
}
