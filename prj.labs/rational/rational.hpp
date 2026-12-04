#pragma once
#ifndef RATIONAL_RATIONAL_HPP_20241113
#define RATIONAL_RATIONAL_HPP_20241113

#include <cstdint>
#include <iosfwd>
class Rat {
public:
	Rat() = default;
	Rat(const Rat&) = default;
	explicit Rat(const std::int32_t num) noexcept : num_(num) {}
	Rat(const std::int32_t num, const std::int32_t den);
	~Rat() = default;
	Rat& operator=(const Rat&) = default;

	std::int32_t num() const noexcept { return num_; }
	std::int32_t den() const noexcept { return den_; }

	bool operator ==(const Rat& rhs) const noexcept;
	bool operator !=(const Rat& rhs) const noexcept;
	bool operator <(const Rat& rhs) const noexcept;
	bool operator >(const Rat& rhs) const noexcept;
	bool operator >=(const Rat& rhs) const noexcept;
	bool operator <=(const Rat& rhs) const noexcept;

	Rat& operator +=(const Rat& rhs) noexcept;
	Rat& operator -=(const Rat& rhs) noexcept;
	Rat& operator *=(const Rat& rhs) noexcept;
	Rat& operator /=(const Rat& rhs);

	Rat& operator +=(const std::int32_t rhs) noexcept;
	Rat& operator -=(const std::int32_t rhs) noexcept;
	Rat& operator *=(const std::int32_t rhs) noexcept;
	Rat& operator /=(const std::int32_t rhs);

	Rat operator -() const noexcept { return { -num_,den_ }; }

	std::ostream& write_to(std::ostream& ostrm) const;

	std::istream& read_from(std::istream& istrm);
private:
	std::int32_t num_ = 0;
	std::int32_t den_ = 1;
	void normalize() noexcept;
};
Rat operator +(const Rat& lhs, const Rat& rhs) noexcept;
Rat operator -(const Rat& lhs, const Rat& rhs) noexcept;
Rat operator *(const Rat& lhs, const Rat& rhs) noexcept;
Rat operator /(const Rat& lhs, const Rat& rhs);

Rat operator +(const Rat& lhs, std::int32_t rhs) noexcept;
Rat operator -(const Rat& lhs, std::int32_t rhs) noexcept;
Rat operator *(const Rat& lhs, std::int32_t rhs) noexcept;
Rat operator /(const Rat& lhs, std::int32_t rhs);

Rat operator +(std::int32_t lhs, const Rat& rhs) noexcept;
Rat operator -(std::int32_t lhs, const Rat& rhs) noexcept;
Rat operator *(std::int32_t lhs, const Rat& rhs) noexcept;
Rat operator /(std::int32_t lhs, const Rat& rhs);
std::ostream& operator<<(std::ostream& ostrm, const Rat& rhs);
std::istream& operator>>(std::istream& istrm, Rat& rhs);
#endif