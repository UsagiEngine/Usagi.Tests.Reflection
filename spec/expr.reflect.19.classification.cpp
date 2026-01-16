#include <meta>

namespace expr::reflect::c19_classification
{
namespace MyNS
{
int global_var;

struct MyType
{
    int member_var;

    void member_func() { }

    using Alias = int;
};
enum class MyEnum
{
    Val,
};
} // namespace MyNS

template <typename T>
void tmpl_func()
{
}

[[maybe_unused]]
static void run_test()
{
    constexpr auto ns       = ^^MyNS;
    constexpr auto var      = ^^MyNS::global_var;
    constexpr auto type     = ^^MyNS::MyType;
    constexpr auto mem_var  = ^^MyNS::MyType::member_var;
    constexpr auto mem_func = ^^MyNS::MyType::member_func;
    constexpr auto alias    = ^^MyNS::MyType::Alias;
    constexpr auto enm      = ^^MyNS::MyEnum;
    constexpr auto enm_val  = ^^MyNS::MyEnum::Val;
    constexpr auto tmpl     = ^^tmpl_func;

    // 1. is_namespace
    static_assert(std::meta::is_namespace(ns));
    static_assert(!std::meta::is_namespace(var));
    static_assert(!std::meta::is_namespace(type));

    // 2. is_variable
    static_assert(std::meta::is_variable(var));
    // Shio: Non-static data members are NOT variables in C++ standard
    // terminology.
    static_assert(!std::meta::is_variable(mem_var));
    static_assert(std::meta::is_nonstatic_data_member(mem_var));

    static_assert(!std::meta::is_variable(type));
    static_assert(!std::meta::is_variable(mem_func));
    static_assert(
        !std::meta::is_variable(enm_val)
    ); // Enumerators are constants, not variables usually (check spec)

    // 3. is_type
    static_assert(std::meta::is_type(type));
    static_assert(std::meta::is_type(alias));
    static_assert(std::meta::is_type(enm));
    static_assert(!std::meta::is_type(var));
    static_assert(!std::meta::is_type(ns));

    // 4. is_function
    static_assert(std::meta::is_function(mem_func));
    static_assert(!std::meta::is_function(var));
    // Templates are not functions themselves, they are templates
    static_assert(!std::meta::is_function(tmpl));

    // 5. is_class_member
    static_assert(std::meta::is_class_member(mem_var));
    static_assert(std::meta::is_class_member(mem_func));
    static_assert(std::meta::is_class_member(alias)); // Types can be members
    static_assert(!std::meta::is_class_member(var));  // Global
    static_assert(!std::meta::is_class_member(ns));
}
} // namespace expr::reflect::c19_classification
