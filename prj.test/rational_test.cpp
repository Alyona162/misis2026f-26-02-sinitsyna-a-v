#include <rational/rational.hpp>

#include <sstream>
#include <stdexcept>

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

TEST_CASE("[rational] constructors and normalization") {
    const Rat zero;
    CHECK(zero.num() == 0);
    CHECK(zero.den() == 1);

    const Rat positive(3);
    CHECK(positive.num() == 3);
    CHECK(positive.den() == 1);

    const Rat negative(-3);
    CHECK(negative.num() == -3);
    CHECK(negative.den() == 1);

    const Rat reduced(6, 8);
    CHECK(reduced.num() == 3);
    CHECK(reduced.den() == 4);

    const Rat negative_num(-6, 2);
    CHECK(negative_num.num() == -3);
    CHECK(negative_num.den() == 1);

    const Rat negative_den(2, -6);
    CHECK(negative_den.num() == -1);
    CHECK(negative_den.den() == 3);

    const Rat both_negative(-6, -8);
    CHECK(both_negative.num() == 3);
    CHECK(both_negative.den() == 4);

    const Rat zero_positive_den(0, 5);
    CHECK(zero_positive_den.num() == 0);
    CHECK(zero_positive_den.den() == 1);

    const Rat zero_negative_den(0, -5);
    CHECK(zero_negative_den.num() == 0);
    CHECK(zero_negative_den.den() == 1);

    CHECK_THROWS_AS(Rat(1, 0), std::invalid_argument);
    CHECK_THROWS_AS(Rat(0, 0), std::invalid_argument);
}

TEST_CASE("[rational] copy and assignment") {
    Rat original(2, 3);
    Rat copy(original);
    CHECK(copy.num() == 2);
    CHECK(copy.den() == 3);

    Rat assigned;
    assigned = original;
    CHECK(assigned.num() == 2);
    CHECK(assigned.den() == 3);

    copy += Rat(1, 3);
    CHECK(copy.num() == 1);
    CHECK(copy.den() == 1);
    CHECK(original.num() == 2);
    CHECK(original.den() == 3);
}

TEST_CASE("[rational] comparisons") {
    const Rat half(1, 2);
    const Rat equivalent(2, 4);
    const Rat third(1, 3);
    const Rat two_thirds(2, 3);

    CHECK(half == equivalent);
    CHECK_FALSE(half == third);
    CHECK_FALSE(half != equivalent);
    CHECK(half != third);
    CHECK(third != two_thirds);

    CHECK(third < half);
    CHECK_FALSE(half < third);
    CHECK_FALSE(half < equivalent);
    CHECK(half > third);
    CHECK_FALSE(third > half);
    CHECK_FALSE(half > equivalent);

    CHECK(third <= half);
    CHECK(half <= equivalent);
    CHECK_FALSE(half <= third);
    CHECK(half >= third);
    CHECK(half >= equivalent);
    CHECK_FALSE(third >= half);

    CHECK(Rat(-1, 2) < Rat(-1, 3));
    CHECK(Rat(-1, 3) < Rat(0));
}

TEST_CASE("[rational] unary minus") {
    const Rat positive(3, 4);
    const Rat negated = -positive;
    CHECK(negated.num() == -3);
    CHECK(negated.den() == 4);
    CHECK(positive.num() == 3);
    CHECK(positive.den() == 4);

    const Rat double_negative = -Rat(-3, 4);
    CHECK(double_negative.num() == 3);
    CHECK(double_negative.den() == 4);

    const Rat zero = -Rat();
    CHECK(zero.num() == 0);
    CHECK(zero.den() == 1);
}

TEST_CASE("[rational] arithmetic with fractions") {
    const Rat a(1, 2);
    const Rat b(1, 3);

    const Rat sum = a + b;
    CHECK(sum.num() == 5);
    CHECK(sum.den() == 6);

    const Rat difference = a - b;
    CHECK(difference.num() == 1);
    CHECK(difference.den() == 6);

    const Rat reverse_difference = b - a;
    CHECK(reverse_difference.num() == -1);
    CHECK(reverse_difference.den() == 6);

    const Rat product = a * b;
    CHECK(product.num() == 1);
    CHECK(product.den() == 6);

    const Rat quotient = a / b;
    CHECK(quotient.num() == 3);
    CHECK(quotient.den() == 2);

    const Rat zero = a - a;
    CHECK(zero.num() == 0);
    CHECK(zero.den() == 1);

    CHECK(a.num() == 1);
    CHECK(a.den() == 2);
    CHECK(b.num() == 1);
    CHECK(b.den() == 3);
}

TEST_CASE("[rational] compound assignment with fractions") {
    Rat value(1, 2);

    CHECK(&(value += Rat(1, 3)) == &value);
    CHECK(value.num() == 5);
    CHECK(value.den() == 6);

    CHECK(&(value -= Rat(1, 3)) == &value);
    CHECK(value.num() == 1);
    CHECK(value.den() == 2);

    CHECK(&(value *= Rat(2, 3)) == &value);
    CHECK(value.num() == 1);
    CHECK(value.den() == 3);

    CHECK(&(value /= Rat(2, 3)) == &value);
    CHECK(value.num() == 1);
    CHECK(value.den() == 2);
}

TEST_CASE("[rational] same object on both sides") {
    Rat a(2, 3);
    a += a;
    CHECK(a.num() == 4);
    CHECK(a.den() == 3);

    Rat b(2, 3);
    b -= b;
    CHECK(b.num() == 0);
    CHECK(b.den() == 1);

    Rat c(2, 3);
    c *= c;
    CHECK(c.num() == 4);
    CHECK(c.den() == 9);

    Rat d(2, 3);
    d /= d;
    CHECK(d.num() == 1);
    CHECK(d.den() == 1);
}

TEST_CASE("[rational] arithmetic with integers") {
    Rat half(1, 2);

    const Rat sum = half + 2;
    CHECK(sum.num() == 5);
    CHECK(sum.den() == 2);

    const Rat difference = half - 2;
    CHECK(difference.num() == -3);
    CHECK(difference.den() == 2);

    const Rat product = half * 2;
    CHECK(product.num() == 1);
    CHECK(product.den() == 1);

    const Rat quotient = half / 2;
    CHECK(quotient.num() == 1);
    CHECK(quotient.den() == 4);

    const Rat reverse_sum = 2 + half;
    CHECK(reverse_sum.num() == 5);
    CHECK(reverse_sum.den() == 2);

    const Rat reverse_difference = 2 - half;
    CHECK(reverse_difference.num() == 3);
    CHECK(reverse_difference.den() == 2);

    const Rat reverse_product = 2 * half;
    CHECK(reverse_product.num() == 1);
    CHECK(reverse_product.den() == 1);

    const Rat reverse_quotient = 2 / half;
    CHECK(reverse_quotient.num() == 4);
    CHECK(reverse_quotient.den() == 1);

    CHECK(half.num() == 1);
    CHECK(half.den() == 2);

    Rat value(1, 2);

    CHECK(&(value += 2) == &value);
    CHECK(value.num() == 5);
    CHECK(value.den() == 2);

    CHECK(&(value -= 2) == &value);
    CHECK(value.num() == 1);
    CHECK(value.den() == 2);

    CHECK(&(value *= 2) == &value);
    CHECK(value.num() == 1);
    CHECK(value.den() == 1);

    CHECK(&(value /= 2) == &value);
    CHECK(value.num() == 1);
    CHECK(value.den() == 2);
}

TEST_CASE("[rational] output through write_to") {
    std::ostringstream output;
    const Rat value(-6, 8);

    CHECK(&value.write_to(output) == &output);
    CHECK(output.str() == "-3/4");
    CHECK(value.num() == -3);
    CHECK(value.den() == 4);
}

TEST_CASE("[rational] input through read_from") {
    SUBCASE("valid input is normalized") {
        std::istringstream input("6/-8");
        Rat value;

        CHECK(&value.read_from(input) == &input);
        CHECK_FALSE(input.fail());
        CHECK(value.num() == -3);
        CHECK(value.den() == 4);
    }

    SUBCASE("zero numerator") {
        std::istringstream input("0/5");
        Rat value(1, 2);

        value.read_from(input);
        CHECK_FALSE(input.fail());
        CHECK(value.num() == 0);
        CHECK(value.den() == 1);
    }

    SUBCASE("invalid input preserves the previous value") {
        for (const char* text : { "3/0", "3?4", "abc", "3/", "" }) {
            CAPTURE(text);
            std::istringstream input(text);
            Rat value(1, 2);

            value.read_from(input);
            CHECK(input.fail());
            CHECK(value.num() == 1);
            CHECK(value.den() == 2);
        }
    }
}

TEST_CASE("[rational] division by zero") {
    Rat value(2, 3);

    CHECK_THROWS_AS(value / Rat(0), std::invalid_argument);

    CHECK_THROWS_AS(value /= Rat(0), std::invalid_argument);
    CHECK(value.num() == 2);
    CHECK(value.den() == 3);

    CHECK_THROWS_AS(value /= 0, std::invalid_argument);
    CHECK(value.num() == 2);
    CHECK(value.den() == 3);
}