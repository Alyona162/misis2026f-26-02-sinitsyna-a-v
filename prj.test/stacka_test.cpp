#include <stdexcept>
#include <vector>

#include <stacka/stacka.hpp>

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

TEST_CASE("stacka: empty stack") {
    stacka stack;
    const stacka& view = stack;

    CHECK(stack.is_empty());
    stack.pop();
    CHECK(stack.is_empty());

    CHECK_THROWS_AS(stack.top(), std::out_of_range);
    CHECK_THROWS_AS(view.top(), std::out_of_range);
}

TEST_CASE("stacka: push, pop and top") {
    stacka stack;
    stack.push(10);
    stack.push(20);
    REQUIRE_FALSE(stack.is_empty());

    const stacka& view = stack;
    CHECK(view.top() == 20);

    stack.top() = 30;
    CHECK(view.top() == 30);

    stack.pop();
    CHECK(stack.top() == 10);
    stack.pop();
    CHECK(stack.is_empty());
}

TEST_CASE("stacka: copy constructor") {
    stacka original;
    original.push(10);
    stacka copy(original);
    CHECK(copy.top() == 10);
    copy.top() = 20;   
    CHECK(original.top() == 10);
}
TEST_CASE("stacka: clear") {
    stacka stack;
    stack.push(10);
    stack.push(20);
    stack.clear();
    REQUIRE(stack.is_empty());

    stack.push(30);
    CHECK(stack.top() == 30);
}