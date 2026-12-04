#include <rational/rational.hpp>
#include <stdexcept>
#include <algorithm>
#include <istream>
#include <ostream>
Rat::Rat(const std::int32_t num, const std::int32_t den) :num_(num),den_(den){
	if (den_ == 0) {
		throw std::invalid_argument("На ноль делить нельзя");
	}
	normalize();
}
void Rat::normalize() noexcept {
	if (num_ < 0 && den_ < 0) {
		num_ = num_ * -1;
		den_ = den_ * -1;
		std::int32_t dell = 1;
		for (std::int32_t i = 1; i <= std::max(num_, den_); ++i) {
			if (num_ % i == 0 && den_ % i == 0) {
				dell = static_cast<std::int32_t>(i);
			}
		}
		num_ = num_ / dell;
		den_ = den_ / dell;
	}
	else if (num_ < 0 && den_>0) {
		std::int32_t dell = 1;
		for (std::int32_t i = 1; i <= std::max(num_, den_); ++i) {
			if (num_ % i == 0 && den_ % i == 0) {
				dell = static_cast<std::int32_t>(i);
			}
		}
		num_ = num_ / dell;
		den_ = den_ / dell;

	}
	else if (num_ > 0 && den_ < 0) {
		num_ = num_ * -1;
		den_ = den_ * -1;
		std::int32_t dell = 1;
		for (std::int32_t i = 1; i <= std::max(num_, den_); ++i) {
			if (num_ % i == 0 && den_ % i == 0) {
				dell = static_cast<std::int32_t>(i);
			}
		}
		num_ = num_ / dell;
		den_ = den_ / dell;
	}
	else if (num_ > 0 && den_ > 0) {
		std::int32_t dell = 1;
		for (std::int32_t i = 1; i <= std::max(num_, den_); ++i) {
			if (num_ % i == 0 && den_ % i == 0) {
				dell = static_cast<std::int32_t>(i);
			}
		}
		num_ = num_ / dell;
		den_ = den_ / dell;
	}
	else if (num_ == 0) {
		den_ = 1;
	}
}
bool Rat::operator ==(const Rat& rhs) const noexcept {
	return num_ == rhs.num_ && den_ == rhs.den_;
}
bool Rat::operator !=(const Rat& rhs) const noexcept {
	return !(*this == rhs);
}
bool Rat::operator >=(const Rat& rhs) const noexcept {
	return num_ * rhs.den_ >= rhs.num_ * den_;
}
bool Rat::operator <=(const Rat& rhs) const noexcept {
	return num_ * rhs.den_ <= rhs.num_ * den_;
}
bool Rat::operator >(const Rat& rhs) const noexcept {
	return num_ * rhs.den_ > rhs.num_ * den_;
}
bool Rat::operator <(const Rat& rhs) const noexcept {
	return num_ * rhs.den_ < rhs.num_ * den_;
}
Rat& Rat::operator+=(const Rat& rhs) noexcept {
	num_ = num_ * rhs.den_ + rhs.num_ * den_;
	den_ = den_ * rhs.den_;
	normalize();
	return *this;
}
Rat& Rat::operator -=(const Rat& rhs) noexcept {
	num_ = num_ * rhs.den_ - rhs.num_ * den_;
	den_ = den_ * rhs.den_;
	normalize();
	return *this;
}
Rat& Rat::operator *=(const Rat& rhs) noexcept {
	num_ = num_ * rhs.num_;
	den_ = den_ * rhs.den_;
	normalize();
	return *this;
}
Rat& Rat::operator/=(const Rat& rhs) {
    if (rhs.num_ == 0) {
        throw std::invalid_argument("Division by zero");
    }
    const auto new_num = num_ * rhs.den_;
    const auto new_den = den_ * rhs.num_;
    num_ = new_num;
    den_ = new_den;
	normalize();
	return *this;
}
Rat& Rat::operator +=(const std::int32_t rhs) noexcept {
	return operator+=(Rat(rhs));
}
Rat& Rat::operator -=(const std::int32_t rhs) noexcept {
	return operator-=(Rat(rhs));
}
Rat& Rat::operator *=(const std::int32_t rhs) noexcept {
	return operator*=(Rat(rhs));
}
Rat& Rat::operator/=(const std::int32_t rhs) {
	return operator/=(Rat(rhs));
}
Rat operator+(const Rat& lhs, const Rat& rhs) noexcept {
	Rat result(lhs);
	result += rhs;
	return result;
}
Rat operator-(const Rat& lhs, const Rat& rhs) noexcept {
	Rat result(lhs);
	result -= rhs;
	return result;
}
Rat operator*(const Rat& lhs, const Rat& rhs) noexcept {
	Rat result(lhs);
	result *= rhs;
	return result;
}
Rat operator/(const Rat& lhs, const Rat& rhs) {
	Rat result(lhs);
	result /= rhs;
	return result;
}
Rat operator+(const Rat& lhs, const std::int32_t rhs) noexcept {
	Rat result(lhs);
	result += rhs;
	return result;
}
Rat operator-(const Rat& lhs, std::int32_t rhs) noexcept {
	Rat result(lhs);
	result -= rhs;
	return result;
}
Rat operator*(const Rat& lhs, std::int32_t rhs) noexcept {
	Rat result(lhs);
	result *= rhs;
	return result;
}
Rat operator/(const Rat& lhs, std::int32_t rhs) {
	Rat result(lhs);
	result /= rhs;
	return result;
}
Rat operator+(const std::int32_t lhs, const Rat& rhs) noexcept {
	return operator+(rhs, lhs);
}
Rat operator-(const std::int32_t lhs, const Rat& rhs) noexcept {
	return Rat(lhs) - rhs;
}
Rat operator*(const std::int32_t lhs, const Rat& rhs) noexcept {
	return operator*(rhs, lhs);
}
Rat operator/(const std::int32_t lhs, const Rat& rhs) {
	return Rat(lhs) / rhs;
}
std::ostream& Rat::write_to(std::ostream& ostrm) const {
	return ostrm << num_ << '/' << den_;
}

std::istream& Rat::read_from(std::istream& istrm) {
	std::int32_t num = 0;
	std::int32_t den = 1;
	char separator = '\0';

	if (!(istrm >> num >> separator >> den)) {
		return istrm;
	}

	if (separator != '/' || den == 0) {
		istrm.setstate(std::ios::failbit);
		return istrm;
	}
	*this = Rat(num, den);
	return istrm;
}

std::ostream& operator<<(std::ostream& ostrm, const Rat& rhs) {
	return rhs.write_to(ostrm);
}

std::istream& operator>>(std::istream& istrm, Rat& rhs) {
	return rhs.read_from(istrm);
}