#include <meta>

namespace expr::reflect::c14_values
{
constexpr int GlobalConst = 12'345;

enum class Status
{
    Ok,
    Err,
};

[[maybe_unused]]
static void run_test()
{
    // 1. Reflecting a Constant Expression
    constexpr auto info = ^^GlobalConst;

    // Check Storage Duration
    static_assert(std::meta::has_static_storage_duration(info));

    // 2. Extract Value
    // We expect value_of<T>(info) to return the constexpr value
    // Shio: value_of<T> is replaced by extract<T>. value_of is now constant_of.
    constexpr int extracted = std::meta::extract<int>(info);
    static_assert(extracted == 12'345);

    if(extracted != 12'345) throw "value_of<int> runtime failed";

    // 3. Reflecting Enumerator Values
    constexpr auto   enum_info = ^^Status::Err;
    constexpr Status s         = std::meta::extract<Status>(enum_info);

    if(s != Status::Err) throw "value_of<Enum> runtime failed";

    // 4. Value Equality
    // Two different constexpr variables with same value are DISTINCT entities,
    // even if values are equal.
    [[maybe_unused]]
    constexpr int A = 10;
    [[maybe_unused]]
    constexpr int B = 10;
    static_assert(^^A != ^^B); // Identity is the variable, not the value.
}
} // namespace expr::reflect::c14_values
