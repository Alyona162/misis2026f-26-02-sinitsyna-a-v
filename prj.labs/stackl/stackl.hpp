
#pragma once
#ifndef STACKL_STACKL_HPP_20241203
#define STACKL_STACKL_HPP_20241203
 
#include <cstddef>
#include <cstdint>

class StackL final{
public:
    using T = std::uint64_t;
    StackL() = default;
    StackL(const StackL& src);
    ~StackL();
    StackL& operator=(const StackL& other); 

    [[nodiscard]] bool is_empty() const noexcept;
    void pop() noexcept;
    void push(const T value);
    [[nodiscard]] T& top() &;
    [[nodiscard]] const T& top() const &;
    void clear() noexcept;

private:
    struct Node{
        T value = T();
        Node* next = nullptr;
    };
    Node* head_ = nullptr;
};

#endif