#pragma once
#ifndef STACKL_STACKA_HPP_20251128
#define STACKL_STACKA_HPP_20251128

#include <cstdint>
#include <cstddef>

class stacka {
public:
	stacka();
	stacka(const stacka& src);
	~stacka();
	stacka& operator =(const stacka& src);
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