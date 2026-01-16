#include <meta>

namespace prop::p3289::consteval_block
{
// Test 1: Basic Execution
consteval
{
    static_assert(true, "Consteval block executing");
}

// Test 2: Side Effects in Compilation Context
// (e.g., verifying things via static_assert)
consteval
{
    constexpr int x = 10;
    constexpr int y = 20;
    static_assert(x + y == 30);
}

// Test 3: Interactions with Reflection
struct S
{
    int x;
};

consteval
{
    constexpr auto info = ^^S;
    static_assert(std::meta::identifier_of(info) == "S");
}

// Test 4: Injection into surrounding scope (Expansion Statements)
// If your fork supports expansion from consteval blocks (P1306 + P3289 combo)
// This might look like `template for` at block scope.
/*
consteval {
    // This area is often experimental.
    // Basic verification is just that the block parses and runs.
}
*/
} // namespace prop::p3289::consteval_block
