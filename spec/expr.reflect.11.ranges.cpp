#include <algorithm>
#include <meta>
#include <ranges>
#include <string_view>
#include <vector>

namespace expr::reflect::c11_ranges
{
struct Container
{
    int    a;
    float  b;
    double c;
    int    d;
};

[[maybe_unused]]
static void run_test()
{
    consteval
    {
        constexpr auto info    = ^^Container;
        auto           members = std::meta::nonstatic_data_members_of(
            info, std::meta::access_context::unchecked()
        );

        // 1. Standard Algorithms (std::count_if)
        // Count members with type 'int'
        auto count_int = std::count_if(
            members.begin(), members.end(), [](std::meta::info m) {
                return std::meta::type_of(m) == ^^int;
            }
        );
        if(count_int != 2) throw "std::count_if failed";

        // 2. Ranges Views (std::views::filter)
        // Create a compile-time view of members that are 'double'
        auto doubles = members | std::views::filter([](std::meta::info m) {
            return std::meta::type_of(m) == ^^double;
        });

        // Verify we found exactly one 'double' (field c)
        int found_count = 0;
        for(auto m : doubles)
        {
            if(std::meta::identifier_of(m) != "c")
                throw "Range filter mismatch";
            found_count++;
        }
        if(found_count != 1) throw "Range filter count mismatch";

        // 3. Concept Check
        static_assert(std::ranges::forward_range<decltype(members)>);
        static_assert(std::ranges::borrowed_range<decltype(members)>);
    }
}
} // namespace expr::reflect::c11_ranges
