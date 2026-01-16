#include <meta>
#include <string>

namespace
{
namespace __impl
{
template <auto... vals>
struct replicator_type
{
    template <typename F>
    consteval auto operator>>(F body) const -> decltype(auto)
    {
        return body.template operator()<vals...>();
    }
};

template <auto... vals>
replicator_type<vals...> replicator = { };
} // namespace __impl

template <typename R>
consteval auto expand_all(R range)
{
    std::vector<std::meta::info> args;
    for(auto r : range)
    {
        args.push_back(std::meta::reflect_constant(r));
    }
    return std::meta::substitute(^^__impl::replicator, args);
}

template <typename T>
consteval auto struct_to_tuple(const T & t)
{
    constexpr auto ctx = std::meta::access_context::current();
    return [:expand_all(std::meta::nonstatic_data_members_of(^^T, ctx)):] >>
        [&]<auto... members> { return std::make_tuple(t.[:members:]...); };
}

struct S
{
    int         x;
    char        y;
    std::string z;
};

consteval
{
    constexpr auto parts =
        struct_to_tuple(S { .x = 1, .y = 'x', .z = "hello" });
    static_assert(std::same_as<
        std::remove_const_t<decltype(parts)>,
        std::tuple<int, char, std::string>
    >);
    static_assert(std::get<0>(parts) == 1);
    static_assert(std::get<1>(parts) == 'x');
    static_assert(std::get<2>(parts) == "hello");
}
} // namespace

// clang-format off
// todo crash
//   1>  1.	<eof> parser at end of file
//   1>  2.	p2996\p2996-e14-StructToTuple-crash.cpp:19:26: instantiating variable definition '(anonymous namespace)::__impl::replicator<^^(declaration), ^^(declaration), ^^(declaration)>'
//   1>  3.	p2996\p2996-e14-StructToTuple-crash.cpp:19:26: Mangling declaration '(anonymous namespace)::__impl::replicator'
//   1>  Exception Code: 0xC000001D
//   1>   #0 0x00007ff7513673ab `anonymous namespace'::MicrosoftCXXNameMangler::mangleTemplateArgValue
//   maybe related to https://github.com/bloomberg/clang-p2996/issues/120?
// clang-format on
