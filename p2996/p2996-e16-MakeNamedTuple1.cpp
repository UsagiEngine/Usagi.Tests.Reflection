#include <algorithm>
#include <meta>

namespace
{
template <size_t N>
struct fixed_string
{
    char data[N];

    constexpr fixed_string(const char (&s)[N]) { std::copy(s, s + N, data); }

    constexpr auto view() const -> std::string_view { return data; }
};

template <class T, fixed_string Name>
struct pair
{
    static constexpr auto name() -> std::string_view { return Name.view(); }

    using type = T;
};

template <class... Tags>
consteval auto make_named_tuple(std::meta::info type, Tags... tags)
{
    std::vector<std::meta::info> nsdms;
    auto                         f = [&]<class Tag>(Tag tag) {
        nsdms.push_back(
            std::meta::data_member_spec(
                dealias(^^typename Tag::type), { .name = Tag::name() }
            )
        );
    };
    (f(tags), ...);
    return define_aggregate(type, nsdms);
}

struct R2;

consteval
{
    make_named_tuple(^^R2, pair<int, "x"> { }, pair<double, "y"> { });
}

consteval
{
    static_assert(std::meta::is_complete_type(^^R2));
    constexpr auto ctx2 = std::meta::access_context::current();
    static_assert(
        std::meta::type_of(
            std::meta::nonstatic_data_members_of(^^R2, ctx2)[0]
        ) == ^^int
    );
    static_assert(
        std::meta::identifier_of(
            std::meta::nonstatic_data_members_of(^^R2, ctx2)[0]
        ) == std::string_view("x")
    );
    static_assert(
        std::meta::type_of(
            std::meta::nonstatic_data_members_of(^^R2, ctx2)[1]
        ) == ^^double
    );
    static_assert(
        std::meta::identifier_of(
            std::meta::nonstatic_data_members_of(^^R2, ctx2)[1]
        ) == std::string_view("y")
    );
}
} // namespace
