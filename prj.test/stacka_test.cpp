#include <stdexcept>
#include <vector>

#include <stacka/stacka.hpp>

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

TEST_CASE("StackA: empty stack") {
    StackA stack;
    const StackA& view = stack;

    CHECK(stack.is_empty());
    stack.pop();
    CHECK(stack.is_empty());

    CHECK_THROWS_AS(stack.top(), std::out_of_range);
    CHECK_THROWS_AS(view.top(), std::out_of_range);
}

TEST_CASE("StackA: push, pop and top") {
    StackA stack;
    stack.push(10);
    stack.push(20);
    REQUIRE_FALSE(stack.is_empty());

    const StackA& view = stack;
    CHECK(view.top() == 20);

    stack.top() = 30;
    CHECK(view.top() == 30);

    stack.pop();
    CHECK(stack.top() == 10);
    stack.pop();
    CHECK(stack.is_empty());
}

TEST_CASE("StackA: copy constructor") {
    StackA original;
    original.push(10);
    StackA copy(original);
    CHECK(copy.top() == 10);
    copy.top() = 20;   
    CHECK(original.top() == 10);
}
TEST_CASE("StackA: clear") {
    StackA stack;
    stack.push(10);
    stack.push(20);
    stack.clear();
    REQUIRE(stack.is_empty());

    stack.push(30);
    CHECK(stack.top() == 30);
}
TEST_CASE("StackA: push into copy") {
    StackA original;
    original.push(1);
    original.push(2);
    original.push(3);

    StackA copy(original);
    copy.push(4);
    CHECK(copy.top() == 4);
    CHECK(original.top() == 3);
}