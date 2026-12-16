
#include <stdexcept>

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

#include <stackl/stackl.hpp>

TEST_CASE("Add one element") {
    stackl stack;

    stack.push(10);

    REQUIRE_FALSE(stack.is_empty());
    CHECK(stack.top() == 10);
}

TEST_CASE("Top in empty stack") {
    stackl stack;

    CHECK_THROWS_AS(stack.top(), std::out_of_range);

    const stackl& const_stack = stack;

    CHECK_THROWS_AS(const_stack.top(), std::out_of_range);
}

TEST_CASE("Clear") {
    stackl stack;

    stack.push(30);
    stack.push(20);
    stack.push(10);

    stack.clear();

    CHECK(stack.is_empty());

    stack.push(40);

    REQUIRE_FALSE(stack.is_empty());
    CHECK(stack.top() == 40);
}

TEST_CASE("Copy empty stack") {
    stackl source;
    stackl copy(source);

    CHECK(copy.is_empty());

    copy.push(10);

    CHECK(copy.top() == 10);
    CHECK(source.is_empty());
}

TEST_CASE("Copy non-empty stack") {
    stackl source;

    source.push(10);
    source.push(20);
    source.push(30);

    stackl copy(source);

    CHECK(copy.top() == 30);

    copy.pop();

    CHECK(copy.top() == 20);
    CHECK(source.top() == 30);
}

TEST_CASE("Copy assignment") {
    stackl source;

    source.push(10);
    source.push(20);

    stackl copy;
    copy.push(100);

    copy = source;

    CHECK(copy.top() == 20);

    source.pop();

    CHECK(source.top() == 10);
    CHECK(copy.top() == 20);
}

TEST_CASE("Self assignment") {
    stackl stack;

    stack.push(10);
    stack.push(20);

    stack = stack;

    CHECK(stack.top() == 20);

    stack.pop();

    CHECK(stack.top() == 10);
}
