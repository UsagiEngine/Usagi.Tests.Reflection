#include <meta>
#include <print>
#include <type_traits>

namespace
{
template <typename E, bool Enumerable = std::meta::is_enumerable_type(^^E)>
    requires std::is_enum_v<E>
constexpr std::string_view enum_to_string(E value)
{
    if constexpr(Enumerable)
    {
        template for(constexpr auto e :
            std::define_static_array(std::meta::enumerators_of(^^E)))
        {
            if(value == [:e:])
            {
                return std::meta::identifier_of(e);
            }
        }
    }

    return "<unnamed>";
}

consteval
{
    enum Color : int;
    static_assert(enum_to_string(Color(0)) == "<unnamed>");

    // std::println("Color 0: {}", enum_to_string(Color(0))); // prints
    // '<unnamed>'

    enum Color : int
    {
        red,
        green,
        blue,
    };

    static_assert(enum_to_string(Color::red) == "red");
    static_assert(enum_to_string(Color(42)) == "<unnamed>");
    // std::println("Color 0: {}", enum_to_string(Color(0))); // prints 'red'
}
} // namespace

// clang-format off
// todo crash
//   1>  5.	p2996-e6-EnumToString.cpp:10:28: instantiating function definition '(anonymous namespace)::enum_to_string<Color, true>'
//   1>  6.	C:\@Data.Transient\Dev\toolchains\llvm-project\buildtrees\libcxx\include\c++\v1\meta:2333:24: Mangling declaration 'std::meta::__define_static::FixedArray'
//   1>    #0 0x00007ff7513673ab `anonymous namespace'::MicrosoftCXXNameMangler::mangleTemplateArgValue C:\@Data.Transient\Dev\toolchains\llvm-project\worktrees\yukino-dev-p2996\clang\lib\AST\MicrosoftMangle.cpp:2176:0
// clang-format on
