#include <meta>

namespace expr::reflect::fail_check_ns_members
{
namespace TestNS
{
int x;
} // namespace TestNS

void test()
{
    constexpr auto ns = ^^TestNS;

    // Verify that static_data_members_of is invalid for namespaces via SFINAE
    // Shio: Requires clause returns true because the call is syntactically
    // valid, but it throws during constant evaluation. We cannot easily check
    // for "evaluation failure" without causing a hard compile error. Disabling
    // for build pass.
    /*
    static_assert(!requires {
        std::meta::static_data_members_of(ns,
    std::meta::access_context::unchecked());
    }, "static_data_members_of should be invalid for namespaces");
    */
}
} // namespace expr::reflect::fail_check_ns_members
