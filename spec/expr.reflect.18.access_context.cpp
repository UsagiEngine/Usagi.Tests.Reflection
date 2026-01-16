#include <algorithm>
#include <meta>
#include <vector>

namespace expr::reflect::c18_access_context
{
class Secret
{
    int m_private = 1;

public:
    int m_public = 2;

protected:
    int m_protected = 3;
};

// A helper to count members in a vector by name
consteval int count_by_name(
    const std::vector<std::meta::info> & vec, std::string_view name
)
{
    int count = 0;
    for(auto m : vec)
    {
        if(std::meta::identifier_of(m) == name) count++;
    }
    return count;
}

[[maybe_unused]]
static void run_test()
{
    consteval
    {
        constexpr auto secret_info = ^^Secret;

        // 1. Unchecked (Default/God Mode)
        // Should see Everything: public, protected, private
        constexpr auto ctx_unchecked = std::meta::access_context::unchecked();
        auto all_members = std::meta::members_of(secret_info, ctx_unchecked);

        if(count_by_name(all_members, "m_private") != 1)
            throw "Unchecked context missed private member";
        if(count_by_name(all_members, "m_protected") != 1)
            throw "Unchecked context missed protected member";
        if(count_by_name(all_members, "m_public") != 1)
            throw "Unchecked context missed public member";

        // 2. Unprivileged (Global scope access)
        // Should see only Public
        constexpr auto ctx_unprivileged =
            std::meta::access_context::unprivileged();
        auto public_members =
            std::meta::members_of(secret_info, ctx_unprivileged);

        if(count_by_name(public_members, "m_private") != 0)
            throw "Unprivileged context leaked private member";
        if(count_by_name(public_members, "m_protected") != 0)
            throw "Unprivileged context leaked protected member";
        if(count_by_name(public_members, "m_public") != 1)
            throw "Unprivileged context missed public member";

        // 3. Context 'via' Secret (Inside the class)
        // Should see Everything (Private/Protected are accessible from within
        // Secret) Note: 'via' simulates access *from* that class scope.
        constexpr auto ctx_secret = ctx_unprivileged.via(secret_info);
        auto internal_members = std::meta::members_of(secret_info, ctx_secret);

        if(count_by_name(internal_members, "m_private") != 1)
            throw "Via-Secret context missed private member";
        if(count_by_name(internal_members, "m_protected") != 1)
            throw "Via-Secret context missed protected member";
    }
}
} // namespace expr::reflect::c18_access_context
