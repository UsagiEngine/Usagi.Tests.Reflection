#include <meta>
#include <vector>

namespace expr::reflect::c20_deprecations
{
struct Data
{
    int x;
};

static void run_test()
{
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdeprecated-declarations"

    constexpr int  val         = 42;
    constexpr auto info_val    = ^^val;
    constexpr auto info_struct = ^^Data;

    // 1. reflect_value -> reflect_constant
    // Note: reflect_value takes an object, reflect_constant takes an object
    // (Testing the deprecated wrapper)
    constexpr auto r1 = std::meta::reflect_value(val);
    static_assert(std::meta::extract<int>(r1) == 42);

    // 2. value_of(info) -> constant_of(info) -> returns info
    // Wait, your implementation of value_of returns constant_of(r) which
    // returns info? P2996R12 `constant_of` returns `info`. The *extraction* is
    // usually `extract<T>` or `value_of<T>`. Assuming your `value_of(info)` is
    // the old style wrapper for `constant_of`.
    constexpr auto c_info = std::meta::value_of(info_val);
    // Shio: constant_of returns a value reflection, which does not have storage
    // duration. static_assert(std::meta::has_static_storage_duration(c_info));
    static_assert(std::meta::is_value(c_info));

    // 3. members_of(info) [No Access Context]
    // Should default to access_context::unchecked()
    // Shio: Use consteval lambda to avoid persisting vector in constexpr
    // variable
    constexpr bool empty = []() consteval {
        auto members = std::meta::members_of(info_struct);
        return members.empty();
    }();

    if(empty) throw "Deprecated members_of failed";

#pragma clang diagnostic pop
}
} // namespace expr::reflect::c20_deprecations
