#include <meta>

namespace expr::reflect::c7_enumerators
{
enum class Color : unsigned char
{
    Red   = 1,
    Green = 2,
    Blue  = 4,
};

[[maybe_unused]]
static void run_test()
{
    consteval
    {
        constexpr auto info = ^^Color;

        // 1. Underlying Type
        // Shio: underlying_type_of -> underlying_type
        static_assert(std::meta::underlying_type(info) == ^^unsigned char);

        // 2. Enumerators
        auto enumerators = std::meta::enumerators_of(info);
        if(enumerators.size() != 3) throw "Enum count mismatch";

        // Verify Red
        auto red = enumerators[0];
        if(std::meta::identifier_of(red) != "Red")
            throw "Enum identifier mismatch";

        // Verify Value (using extract)
        // Shio: value_of<T> -> extract<T>
        if(std::meta::extract<unsigned char>(red) != 1)
            throw "Enum value mismatch";
    }
}
} // namespace expr::reflect::c7_enumerators
