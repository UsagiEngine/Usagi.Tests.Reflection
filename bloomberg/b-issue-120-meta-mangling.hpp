// todo https://github.com/bloomberg/clang-p2996/issues/120

#include <iostream>
#include <meta>
#include <vector>

namespace bissues::n120
{
// start 'expand' definition
namespace __impl
{
template <auto... vals>
struct replicator_type
{
    template <typename F>
    constexpr void operator>>(F body) const
    {
        (body.template operator()<vals>(), ...);
    }
};

template <auto... vals>
replicator_type<vals...> replicator = { };
} // namespace __impl

template <typename R>
consteval auto expand(R range)
{
    std::vector<std::meta::info> args;
    for(auto r : range)
    {
        args.push_back(std::meta::reflect_constant(r));
    }
    return substitute(^^__impl::replicator, args);
}

// end 'expand' definition

struct MyStruct
{
    std::string Cheese;
    std::string Bacon;
    std::string Burger;
};

static void test_func()
{
    constexpr auto ctx = std::meta::access_context::current();
    template for(constexpr auto a :
        std::define_static_array(template_arguments_of(
            expand(nonstatic_data_members_of(^^MyStruct, ctx))
        )))
    {
        std::println("{}", identifier_of([:a:]));
    }
    std::println("---");
    [:expand(nonstatic_data_members_of(^^MyStruct, ctx)):] >> [&]<auto dm> {
        using T = typename[:type_of(dm):];
        std::cout << identifier_of(dm) << std::endl;
    };
    std::println("---");
    template for(constexpr auto m :
        define_static_array(nonstatic_data_members_of(^^MyStruct, ctx)))
    {
        std::println(identifier_of(m));
    }
}
} // namespace bissue::n120
