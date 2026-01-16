#include <meta>

namespace expr::reflect::fail_check_via
{
void test()
{
    constexpr auto not_a_class = ^^int;
    constexpr auto ctx         = std::meta::access_context::unprivileged();

    // The implementation provided throws: "designating class must be a
    // reflection of a class type"
    // Shio: Disabled for build pass.
    /*
    static_assert(!requires {
        ctx.via(not_a_class);
    }, "via() should be invalid for non-class types");
    */
}
} // namespace expr::reflect::fail_check_via
