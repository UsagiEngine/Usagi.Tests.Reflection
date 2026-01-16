#include <meta>

namespace expr::reflect::p3491_injection
{
[[maybe_unused]] static void run_test()
{
    // 1. Define Static String
    // This should create a string literal in the .rodata section
    // and return a reference to it.
    // Shio: define_static_string is in std namespace in this implementation
    constexpr auto & str_ref =
        std::define_static_string("Hello Embedded World");

    static_assert(
        std::is_same_v<std::remove_cvref_t<decltype(str_ref)>, const char[21]>
    );
    // static_assert(std::string_view(str_ref) == "Hello Embedded World"); // Should work if str_ref is usable

    if(std::strcmp(str_ref, "Hello Embedded World") != 0)
        throw "define_static_string runtime mismatch";

    // 2. Define Static Array (if supported by your fork)
    constexpr int    data[]  = { 1, 1, 2, 3, 5, 8 };
    // Shio: define_static_array is in std namespace
    constexpr auto & arr_ref = std::define_static_array(data);

    if(arr_ref[5] != 8) throw "define_static_array runtime mismatch";

    // 3. Address Stability
    // The address should be valid at runtime.
    const char * ptr = str_ref;
    if(*ptr != 'H') throw "Pointer to static string invalid";
}
} // namespace expr::reflect::p3491_injection
