#include <meta>
#include <string_view>

namespace expr::reflect::c3_identifiers
{
namespace MyNS
{
struct MyStruct
{
    int val;
};
} // namespace MyNS

[[maybe_unused]]
static void run_test()
{
    constexpr auto info_ns     = ^^MyNS;
    constexpr auto info_struct = ^^MyNS::MyStruct;
    constexpr auto info_mem    = ^^MyNS::MyStruct::val;

    // 1. identifier_of (Unqualified name)
    // P2996: Returns the identifier as a string_view.
    static_assert(std::meta::identifier_of(info_ns) == "MyNS","identifier_of(NS) failed");
    static_assert(std::meta::identifier_of(info_struct) == "MyStruct","identifier_of(Struct) failed");
    static_assert(std::meta::identifier_of(info_mem) == "val","identifier_of(Member) failed");

    // 2. display_name_of (Implementation defined, usually qualified or pretty)
    // Note: Verify exact string against your Clang fork's behavior (usually
    // fully qualified).
    constexpr std::string_view display = std::meta::display_string_of(info_struct);
    // Usually "expr::reflect::c3_identifiers::MyNS::MyStruct"
    static_assert(display.find("MyStruct") != std::string_view::npos,"display_name_of failed to contain basic name");

    // 3. has_identifier
    static_assert(std::meta::has_identifier(info_struct));
   // Fundamental types usually don't have *identifiers* in the strict
    // grammar sense
    static_assert(!std::meta::has_identifier(^^int));
}
} // namespace expr::reflect::c3_identifiers
