// RUN: %clang_cc1 -std=c++26 -fyukino-templates -fsyntax-only -verify %s
// expected-no-diagnostics

#if !__has_feature(ext_usagi_reflect_templates)
    #error "Usagi template reflection extension required"
#endif

#include <meta>

/*
namespace usagi::meta
{
namespace detail
{
// IDs must match those in clang/lib/AST/MetaFunctions.cpp
enum : unsigned
{
    __usagi_metafn_template_parameters_of = 128,
    __usagi_metafn_is_type_template_parameter,
    __usagi_metafn_is_non_type_template_parameter,
    __usagi_metafn_is_template_template_parameter,
    __usagi_metafn_is_template_parameter_pack,
    __usagi_metafn_is_concept,
    __usagi_metafn_type_constraint_of,
};
} // namespace detail

// --- Wrapper Functions (Simulating usagi/meta/template_reflection.hpp) ---

template <std::meta::info TemplateDecl>
consteval std::vector<std::meta::info> template_parameters_of()
{
    return __metafunction(
        detail::__usagi_metafn_template_parameters_of, TemplateDecl);
}

consteval bool is_type_template_parameter(std::meta::info r)
{
    return __metafunction(
        detail::__usagi_metafn_is_type_template_parameter, r);
}

consteval bool is_non_type_template_parameter(std::meta::info r)
{
    return __metafunction(
        detail::__usagi_metafn_is_non_type_template_parameter, r);
}

consteval bool is_template_template_parameter(std::meta::info r)
{
    return __metafunction(
        detail::__usagi_metafn_is_template_template_parameter, r);
}

consteval bool is_template_parameter_pack(std::meta::info r)
{
    return __metafunction(
        detail::__usagi_metafn_is_template_parameter_pack, r);
}

consteval std::meta::info type_constraint_of(std::meta::info r)
{
    return __metafunction(detail::__usagi_metafn_type_constraint_of, r);
}
} // namespace usagi::meta
*/

// =============================================================================
// Test Scenarios
// =============================================================================

namespace tests
{
// using namespace usagi::meta;
using namespace std::meta;

// -------------------------------------------------------------------------
// Scenario 1: Comprehensive Class Template
// -------------------------------------------------------------------------
template <
    typename TypeParam,                 // [0] Type
    int NTTPParam,                      // [1] NTTP
    template <typename> class TplParam, // [2] Template-Template
    typename... TypePack                // [3] Type Pack
>
struct Complex
{
};

consteval void test_complex_class()
{
    constexpr auto r      = ^^Complex;
    constexpr auto params = std::define_static_array(template_parameters_of(r));

    static_assert(params.size() == 4, "Incorrect parameter count");

    // [0] typename TypeParam
    constexpr auto p0 = params[0];
    static_assert(is_type_template_parameter(template_parameters_of(r)[0]));
    static_assert(!is_non_type_template_parameter(p0));
    static_assert(!is_template_template_parameter(p0));
    static_assert(!is_template_parameter_pack(p0));
    static_assert(identifier_of(p0) == "TypeParam");

    // [1] int NTTPParam
    constexpr auto p1 = params[1];
    static_assert(!is_type_template_parameter(p1));
    static_assert(is_non_type_template_parameter(p1));
    static_assert(!is_template_template_parameter(p1));
    static_assert(!is_template_parameter_pack(p1));
    static_assert(identifier_of(p1) == "NTTPParam");
    static_assert(type_of(p1) == ^^int);

    // [2] template <typename> class TplParam
    constexpr auto p2 = params[2];
    static_assert(!is_type_template_parameter(p2));
    static_assert(!is_non_type_template_parameter(p2));
    static_assert(is_template_template_parameter(p2));
    static_assert(!is_template_parameter_pack(p2));
    static_assert(identifier_of(p2) == "TplParam");

    // Recursive Reflection on TplParam
    constexpr auto inner_params =
        std::define_static_array(template_parameters_of(p2));
    static_assert(inner_params.size() == 1);
    static_assert(is_type_template_parameter(inner_params[0]));

    // [3] typename... TypePack
    constexpr auto p3 = params[3];
    static_assert(is_type_template_parameter(p3));
    static_assert(is_template_parameter_pack(p3));
    static_assert(identifier_of(p3) == "TypePack");
}

// -------------------------------------------------------------------------
// Scenario 2: Constraints (Concepts)
// -------------------------------------------------------------------------
template <typename T>
concept C1 = (sizeof(T) > 1);

template <
    C1      ConstrainedType, // [0] Constrained Type
    C1 auto ConstrainedVal   // [1] Constrained Auto NTTP
>
struct Constrained
{
};

consteval void test_constraints()
{
    constexpr auto r      = ^^Constrained;
    constexpr auto params = std::define_static_array(template_parameters_of(r));
    static_assert(params.size() == 2);

    // [0] C1 ConstrainedType
    constexpr auto p0 = params[0];
    static_assert(is_type_template_parameter(p0));
    constexpr auto c0 = type_constraint_of(p0);
    static_assert(c0 != std::meta::info(), "Constraint not found on p0");
    static_assert(c0 == ^^C1);

    // [1] C1 auto ConstrainedVal
    constexpr auto p1 = params[1];
    static_assert(is_non_type_template_parameter(p1));
    constexpr auto c1 = type_constraint_of(p1);
    static_assert(c1 != std::meta::info(), "Constraint not found on p1");
    static_assert(c1 == ^^C1);
}

// -------------------------------------------------------------------------
// Scenario 3: NTTP Packs & Types
// -------------------------------------------------------------------------
template <long... Ls>
struct LongPack
{
};

template <auto... As>
struct AutoPack
{
};

consteval void test_nttp_packs()
{
    // LongPack
    constexpr auto p_long = template_parameters_of(^^LongPack)[0];
    static_assert(is_non_type_template_parameter(p_long));
    static_assert(is_template_parameter_pack(p_long));
    static_assert(std::meta::type_of(p_long) == ^^long);

    // AutoPack
    constexpr auto p_auto = template_parameters_of(^^AutoPack)[0];
    static_assert(is_non_type_template_parameter(p_auto));
    static_assert(is_template_parameter_pack(p_auto));
}

// -------------------------------------------------------------------------
// Scenario 4: Function Template & Variable Template
// -------------------------------------------------------------------------
template <typename T>
void func_tpl()
{
}

template <typename T>
int var_tpl = 0;

consteval void test_other_templates()
{
    // Function Template
    constexpr auto func_r = ^^func_tpl;
    constexpr auto func_params =
        std::define_static_array(template_parameters_of(func_r));
    static_assert(func_params.size() == 1);
    static_assert(is_type_template_parameter(func_params[0]));

    // Variable Template
    constexpr auto var_r = ^^var_tpl;
    constexpr auto var_params =
        std::define_static_array(template_parameters_of(var_r));
    static_assert(var_params.size() == 1);
    static_assert(is_type_template_parameter(var_params[0]));
}

// -------------------------------------------------------------------------
// Scenario 5: Unconstrained check
// -------------------------------------------------------------------------
template <typename T>
struct Plain
{
};

consteval void test_unconstrained()
{
    constexpr auto p = template_parameters_of(^^Plain)[0];
    static_assert(type_constraint_of(p) == std::meta::info());
}
} // namespace tests
