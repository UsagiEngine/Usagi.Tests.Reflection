#include <meta>

namespace expr::reflect::c1_unary_reflect
{
struct S
{
    int x;

    static void f() { }

    using type = int;
};

namespace N
{
int global_x;
} // namespace N

consteval void test_reflection_identity()
{
    // 1. Types
    static_assert(^^int == ^^int, "Identity failed for primitive type");
    static_assert(^^int != ^^float, "Identity failed for distinct types");
    static_assert(^^S == ^^S, "Identity failed for user-defined type");

    // 2. Canonicalization (Aliases)
    // Shio: In P2996, reflection of an alias (typedef/using) is DISTINCT from
    // the reflection of the underlying type. We must use dealias() to resolve
    // it.
    using I = int;
    static_assert(^^I != ^^int, "Aliases should have distinct reflection info");
    static_assert(
        std::meta::dealias(^^I) == ^^int,
        "Dealiased type should match underlying"
    );

    static_assert(^^S::type != ^^int, "Member alias should be distinct");
    static_assert(
        std::meta::dealias(^^S::type) == ^^int,
        "Dealiased member alias should be int"
    );

    // 3. Expressions (Values)
    // Note: ^^expr reflects the *syntax* or *entity* referred to, not the
    // value, depending on whether it is an id-expression.
    [[maybe_unused]]
    constexpr int local_i = 0;
    static_assert(^^local_i != ^^N::global_x);
    static_assert(^^S::x == ^^S::x);

    // 4. Namespaces
    static_assert(^^N == ^^N);
    static_assert(^^std != ^^N);

    // 5. Global Scope
    // static_assert(^^:: == ^^::); // Dependent on implementation support for
    // global scope reflection
}

consteval void test_properties()
{
    constexpr auto info = ^^int;
    static_assert(std::meta::is_type(info));
    static_assert(!std::meta::is_value(info));
    static_assert(!std::meta::is_namespace(info));
}
} // namespace expr::reflect::c1_unary_reflect
