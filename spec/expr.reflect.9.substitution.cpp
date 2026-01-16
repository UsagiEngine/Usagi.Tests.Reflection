#include <array>
#include <map>
#include <meta>
#include <vector>

namespace expr::reflect::c9_substitution
{
template <typename T>
struct Wrapper
{
    T val;
};

[[maybe_unused]]
static void run_test()
{
    // 1. Basic Substitution
    // Goal: Instantiate Wrapper<int> via reflection
    constexpr auto tmpl = ^^Wrapper;
    constexpr auto arg  = ^^int;

    constexpr auto instantiated = std::meta::substitute(tmpl, { arg });

    // Verify the result is Wrapper<int>
    static_assert(instantiated == ^^Wrapper<int>);

    // Verify we can splice it back into a real type
    typename[:instantiated:] my_wrapper;
    my_wrapper.val = 42;
    if(my_wrapper.val != 42) throw "Substitution splice failed";

    // 2. Multi-argument Substitution
    // Goal: Instantiate std::map<int, float>
    constexpr auto       map_tmpl = ^^std::map;
    // Shio: Use std::array for constexpr range
    constexpr std::array args     = { ^^int, ^^float };

    constexpr auto map_inst = std::meta::substitute(map_tmpl, args);
    static_assert(map_inst == ^^std::map<int, float>);
}
} // namespace expr::reflect::c9_substitution
