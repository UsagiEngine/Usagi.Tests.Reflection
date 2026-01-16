#include <algorithm>
#include <meta>
#include <vector>

namespace expr::reflect::c4_members
{
struct Base
{
    int base_val;

    void base_func() { }
};

struct Derived : Base
{
    int           x;
    static double y;

    void f() { }

    using Alias = int;

    // Injected class name should typically NOT appear in members_of
    // depending on wording version, but constructors might.
};

[[maybe_unused]]
static void run_test()
{
    consteval
    {
        constexpr auto ctx     = std::meta::access_context::current();
        constexpr auto info    = ^^Derived;
        auto           members = std::meta::members_of(info, ctx);

        // We expect: x, y, f, Alias, (maybe ctors/dtors implied)
        // We do NOT expect: base_val (it's in Base)

        std::vector<std::meta::info> found;
        for(auto m : members)
        {
            found.push_back(m);
        }

        auto has_name = [&](std::string_view name) {
            return std::any_of(
                found.begin(), found.end(), [&](std::meta::info m) {
                    return std::meta::has_identifier(m) &&
                        std::meta::identifier_of(m) == name;
                }
            );
        };

        if(!has_name("x")) throw "Missing member 'x'";
        if(!has_name("y")) throw "Missing member 'y'";
        if(!has_name("f")) throw "Missing member 'f'";
        if(!has_name("Alias")) throw "Missing member 'Alias'";

        // Ensure base members are NOT present in direct members_of
        if(has_name("base_val"))
            throw "Found base member in derived members_of";
    }
}
} // namespace expr::reflect::c4_members
