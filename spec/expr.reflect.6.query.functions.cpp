#include <meta>
#include <vector>

namespace expr::reflect::c6_functions
{
struct TestClass
{
    void simple() { }

    int const_qualified() const { return 0; }

    virtual void virtual_func() noexcept { }

    void params(int a, double b) { }
};

[[maybe_unused]]
static void run_test()
{
    consteval
    {
        constexpr auto simple_info = ^^TestClass::simple;
        constexpr auto const_info  = ^^TestClass::const_qualified;
        constexpr auto virt_info   = ^^TestClass::virtual_func;
        constexpr auto params_info = ^^TestClass::params;

        // 1. Basic Properties
        static_assert(!std::meta::is_const(simple_info));
        static_assert(std::meta::is_const(const_info));

        static_assert(std::meta::is_virtual(virt_info));
        static_assert(!std::meta::is_virtual(simple_info));

        // 2. Return Type
        if(std::meta::return_type_of(const_info) != ^^int)
            throw "return_type_of mismatch";
        if(std::meta::return_type_of(virt_info) != ^^void)
            throw "return_type_of mismatch (void)";

        // 3. Parameters
        // Shio: Use immediate invocation/block to handle vector return
        auto params = std::meta::parameters_of(params_info);
        if(params.size() != 2) throw "Param count mismatch";

        // Parameter 0: int a
        if(std::meta::type_of(params[0]) != ^^int)
            throw "Param 0 type mismatch";
        if(std::meta::identifier_of(params[0]) != "a")
            throw "Param 0 name mismatch";

        // Parameter 1: double b
        if(std::meta::type_of(params[1]) != ^^double)
            throw "Param 1 type mismatch";
    }
}
} // namespace expr::reflect::c6_functions
