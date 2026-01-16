#include <meta>
#include <type_traits>

namespace expr::reflect::c16_sfinae
{
template <typename T>
struct Holder
{
    typename T::type val; // Valid only if T has ::type
};

// A trait that uses reflection substitution to check validity
template <typename T>
consteval bool can_instantiate_holder()
{
    constexpr auto tmpl = ^^Holder;
    constexpr auto arg  = ^^T;

    // We attempt to substitute.
    // In many P2996 implementations, `substitute` returns an invalid/null info
    // or triggers a recoverable error context if it fails.
    // Note: Exact SFINAE behavior depends on implementation details of
    // 'substitute'. Here we check if the result is a valid type reflection.

    // If substitute is SFINAE-friendly:
    if constexpr(requires { typename[:std::meta::substitute(tmpl, { arg }):]; })
    {
        return true;
    }
    else
    {
        return false;
    }
}

struct Good
{
    using type = int;
};

struct Bad
{
};

[[maybe_unused]]
static void run_test()
{
    static_assert(
        can_instantiate_holder<Good>(),
        "SFINAE: Failed to instantiate valid template"
    );
    static_assert(
        !can_instantiate_holder<Bad>(),
        "SFINAE: Instantiated invalid template (should have failed)"
    );
}
} // namespace expr::reflect::c16_sfinae
