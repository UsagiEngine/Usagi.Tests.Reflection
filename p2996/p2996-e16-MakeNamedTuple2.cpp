#include <meta>

namespace
{
consteval auto make_named_tuple(
    std::meta::info                                                     type,
    std::initializer_list<std::pair<std::meta::info, std::string_view>> members
)
{
    std::vector<std::meta::info> nsdms;
    for(auto [type, name] : members)
    {
        nsdms.push_back(std::meta::data_member_spec(type, { .name = name }));
    }
    return std::meta::define_aggregate(type, nsdms);
}

struct R;

consteval
{
    make_named_tuple(^^R, { { ^^int, "x" }, { ^^double, "y" } });
}

consteval
{
    static_assert(std::meta::is_complete_type(^^R));
    constexpr auto ctx2 = std::meta::access_context::current();
    static_assert(
        std::meta::type_of(
            std::meta::nonstatic_data_members_of(^^R, ctx2)[0]
        ) == ^^int
    );
    static_assert(
        std::meta::identifier_of(
            std::meta::nonstatic_data_members_of(^^R, ctx2)[0]
        ) == std::string_view("x")
    );
    static_assert(
        std::meta::type_of(
            std::meta::nonstatic_data_members_of(^^R, ctx2)[1]
        ) == ^^double
    );
    static_assert(
        std::meta::identifier_of(
            std::meta::nonstatic_data_members_of(^^R, ctx2)[1]
        ) == std::string_view("y")
    );
}
} // namespace
