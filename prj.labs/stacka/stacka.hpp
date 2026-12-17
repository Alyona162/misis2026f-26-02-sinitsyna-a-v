#pragma once
#ifndef STACKA_STACKA_HPP_20251128
#define STACKA_STACKA_HPP_20251128

#include <cstdint>
#include <cstddef>

class StackA {
public:
	StackA();
	StackA(const StackA& src);
	~StackA();
	StackA& operator =(const StackA& src);
	bool is_empty() const noexcept;
	void pop() noexcept;
	void push(const int64_t& val);
	int64_t& top();
	const int64_t& top() const;
	void clear() noexcept;
private:
	int64_t* data_ = nullptr;
	std::size_t size_ = 0;
	std::size_t capacity_ = 0;
};
#endif