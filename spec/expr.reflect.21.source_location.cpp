#include <cstring>
#include <meta>
#include <source_location>
#include <string_view>

namespace expr::reflect::c21_source_location
{
struct LocatedStruct
{
    int x;
};

[[maybe_unused]]
static void run_test()
{
    consteval
    {
        constexpr auto info = ^^LocatedStruct;

        // 1. has_source_location -> source_location_of
        // Shio: has_source_location removed. source_location_of returns
        // std::source_location. We assume valid entities return a valid
        // location.
        constexpr auto loc = std::meta::source_location_of(info);
        static_assert(loc.line() != 0);

        // 2. file_of -> loc.file_name()
        constexpr std::string_view file = loc.file_name();
        // Should contain the current filename (loose check)
        if(file.find("expr.reflect.21.source_location.cpp") ==
            std::string_view::npos)
            throw "file_of mismatch";

        // 3. line_of -> loc.line()
        constexpr unsigned line = loc.line();
        // LocatedStruct is around line 6-8.
        if(line < 5 || line > 15) throw "line_of appears incorrect";
    }
}
} // namespace expr::reflect::c21_source_location
