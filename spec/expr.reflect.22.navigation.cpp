#include <meta>

namespace expr::reflect::c22_navigation
{
namespace Outer
{
struct Inner
{
    void func() { }
};
} // namespace Outer

[[maybe_unused]]
static void run_test()
{
    consteval
    {
        constexpr auto info_func  = ^^Outer::Inner::func;
        constexpr auto info_inner = ^^Outer::Inner;
        constexpr auto info_outer = ^^Outer;

        // 1. parent_of (Function -> Class)
        constexpr auto parent1 = std::meta::parent_of(info_func);
        if(parent1 != info_inner) throw "parent_of(func) != Inner";

        // 2. parent_of (Class -> Namespace)
        constexpr auto parent2 = std::meta::parent_of(info_inner);
        if(parent2 != info_outer) throw "parent_of(Inner) != Outer";

        // 3. parent_of (Namespace -> Global/Enclosing)
        constexpr auto parent3 = std::meta::parent_of(info_outer);
        if(parent3 != ^^expr::reflect::c22_navigation)
            throw "parent_of(Outer) != c22_navigation";

        // 4. parent_of (Global Scope)
        // Usually parent_of(global_scope) is null-info or global-scope itself
        // depending on impl. static_assert(std::meta::parent_of(^^::) == ...);
    }
}
} // namespace expr::reflect::c22_navigation
