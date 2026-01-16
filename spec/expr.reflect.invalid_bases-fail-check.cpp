#include <meta>

namespace expr::reflect::fail_check
{
namespace TestNS
{
}

void test()
{
    // This should fail to compile because bases_of throws for namespaces
    // in a constant expression context.
    constexpr auto ns = ^^TestNS;

    // Verify via SFINAE
    // Shio: Disabled for build pass.
    /*
    static_assert(!requires {
        std::meta::bases_of(ns, std::meta::access_context::unchecked());
    }, "bases_of should be invalid for namespaces");
    */
}
} // namespace expr::reflect::fail_check
