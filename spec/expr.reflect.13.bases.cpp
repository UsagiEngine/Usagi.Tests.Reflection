#include <array>
#include <meta>
#include <vector>

namespace expr::reflect::c13_bases
{

struct A
{
};

struct B : virtual A
{
};

struct C : virtual A
{
};

struct D
    : B
    , C
{
};

[[maybe_unused]]
static void run_test()
{
    constexpr auto d_info = ^^D;

    // 1. Direct Bases
    // Shio: Use consteval IIFE to get constexpr array for template for
    constexpr auto bases = []() consteval {
        auto vec =
            std::meta::bases_of(d_info, std::meta::access_context::unchecked());
        return std::array<std::meta::info, 2> { vec[0], vec[1] };
    }();
    static_assert(bases.size() == 2); // B and C

    // 2. Inspecting Base Specifiers
    bool found_b = false;
    bool found_c = false;

    template for(constexpr auto base_spec : bases)
    {
        // base_spec is a specific entity representing the inheritance
        // relationship We usually query the *class* it points to via type_of or
        // similar, depending on your fork's implementation of 'bases_of'
        // result.

        constexpr auto type = std::meta::type_of(base_spec);

        if constexpr(type == ^^B) found_b = true;
        if constexpr(type == ^^C) found_c = true;

        // Check properties
        static_assert(
            std::meta::is_public(base_spec),
            "Inheritance should be public by default for struct"
        );
        static_assert(
            !std::meta::is_virtual(base_spec),
            "Direct inheritance B,C from D is NOT virtual"
        );
    }

    if(!found_b || !found_c) throw "Missing direct bases";

    // 3. Virtual Bases check (on B)
    constexpr auto b_info  = ^^B;
    constexpr auto b_bases = []() consteval {
        auto vec =
            std::meta::bases_of(b_info, std::meta::access_context::unchecked());
        return std::array<std::meta::info, 1> { vec[0] };
    }();
    static_assert(b_bases.size() == 1);

    // Check if inheritance from A is virtual
    static_assert(
        std::meta::is_virtual(b_bases[0]),
        "is_virtual failed for virtual inheritance"
    );
}
} // namespace expr::reflect::c13_bases
