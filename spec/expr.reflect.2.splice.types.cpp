#include <meta>

namespace expr::reflect::c2_splice_nested
{
namespace Inner
{
struct Target
{
    static constexpr int value = 99;
};
} // namespace Inner

consteval std::meta::info get_inner_ns()
{
    return ^^Inner;
}

consteval std::meta::info get_target_type()
{
    return ^^Inner::Target;
}

[[maybe_unused]]
static void run_test()
{
    // Case 1: Namespace Splice
    // AST: Should create NNS(Kind::Splice, ^^Inner) -> NNS(Kind::TypeSpec,
    // Target)
    int v = [:get_inner_ns():] ::Target::value;
    if(v != 99) throw "Namespace NNS splice failed";

    // Case 2: Type Splice in NNS
    // AST: Should create NNS(Kind::Splice, ^^Inner::Target) ->
    // Identifier(value)
    int v2 = [:get_target_type():] ::value;
    if(v2 != 99) throw "Type NNS splice failed";

    // Case 3: Dependent NNS Splice
    // Critical: Checks your MakeNamespacePtrKind and getLocalDataLength logic
    // for Splice.
    // Shio: Changed to use NTTP info because namespaces cannot be type
    // arguments
    auto check_dependent = []<std::meta::info R>() {
        // R is ^^Inner.
        // [: R :]::Target should resolve to Inner::Target
        return [:R:] ::Target::value;
    };

    if(check_dependent.operator()<^^Inner>() != 99)
        throw "Dependent NNS splice failed";
}
} // namespace expr::reflect::c2_splice_nested
