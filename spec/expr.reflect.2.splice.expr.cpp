#include <meta>
#include <type_traits>
#include <vector>

namespace expr::reflect::c2_splice_types
{
struct Base
{
    int val = 42;
};

consteval std::meta::info get_int()
{
    return ^^int;
}

consteval std::meta::info get_base()
{
    return ^^Base;
}

consteval std::meta::info get_vector()
{
    return ^^std::vector;
}

[[maybe_unused]]
static void run_test()
{
    // Case 1: Simple Type Splice
    // The parser must recognize [: ... :] as a type-specifier here.
    [:get_int():] i = 10;
    static_assert(std::is_same_v<decltype(i), int>);

    // Case 2: Elaborated Type Splice
    // Testing `struct [: ... :]` syntax if supported, or implicit tag lookup.
    using B = [:get_base():];
    B instance;
    if(instance.val != 42) throw "Splice failed";

    // Case 3: Template Argument Splice
    // The parser must distinguish between expression-splice and type-splice in
    // template args.
    std::vector<typename[:get_int():]> vec = { 1, 2, 3 };
    static_assert(std::is_same_v<typename decltype(vec)::value_type, int>);

    // Case 4: Disambiguation with 'typename'
    // Critical: Checks DependentNameType logic in your merge.
    auto lambda = []<typename T>() {
        // Here, ^^T is dependent.
        using Res = typename[:^^T:];
        return sizeof(Res);
    };
    if(lambda.operator()<int>() != sizeof(int))
        throw "Dependent typename splice failed";
}
} // namespace expr::reflect::c2_splice_types
