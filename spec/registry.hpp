#pragma once

#include <initializer_list>

// Include all runtime test headers
#include "expr.reflect.10.data.layout.h"
#include "expr.reflect.11.ranges.h"
#include "expr.reflect.12.lambdas.h"
#include "expr.reflect.13.bases.h"
#include "expr.reflect.14.values.h"
#include "expr.reflect.15.bitfields.cpp" // Assuming direct include for unity build
#include "expr.reflect.16.sfinae.cpp"
#include "expr.reflect.17.methods.cpp"
#include "expr.reflect.18.access_context.cpp"
#include "expr.reflect.19.classification.cpp"
#include "expr.reflect.2.splice.expr.h"
#include "expr.reflect.2.splice.nested.h"
#include "expr.reflect.2.splice.types.h"
#include "expr.reflect.20.deprecations.cpp"
#include "expr.reflect.3.query.identifiers.h"
#include "expr.reflect.4.query.members.h"
#include "expr.reflect.5.query.templates.h"
#include "expr.reflect.6.query.functions.h"
#include "expr.reflect.7.query.enumerators.h"
#include "expr.reflect.8.access.h"
#include "expr.reflect.9.substitution.h"
#include "prop.p1306.expansion.h"
#include "prop.p3491.static.injection.h"

namespace spec::tests
{
// Returns a range of meta::info pointing to the static run_test functions.
consteval auto get_test_functions()
{
    // We reflect the static 'run_test' functions from each namespace.
    // Using ^^ to get the reflection of the function itself (P2996).
    constexpr static std::initializer_list<std::meta::info> functions {
        ^^expr::reflect::c2_splice_types::run_test,
        ^^expr::reflect::c2_splice_expr::run_test,
        ^^expr::reflect::c2_splice_nested::run_test,
        ^^expr::reflect::c3_identifiers::run_test,
        ^^expr::reflect::c4_members::run_test,
        ^^expr::reflect::c5_templates::run_test,
        ^^expr::reflect::p3491_injection::run_test,
        ^^expr::reflect::c6_functions::run_test,
        ^^expr::reflect::c7_enumerators::run_test,
        ^^expr::reflect::c9_substitution::run_test,
        ^^expr::reflect::c10_layout::run_test,
        ^^expr::reflect::p1306_expansion::run_test,
        ^^expr::reflect::c8_access::run_test,
        ^^expr::reflect::c11_ranges::run_test,
        ^^expr::reflect::c12_lambdas::run_test,
        ^^expr::reflect::c13_bases::run_test,
        ^^expr::reflect::c14_values::run_test,
        ^^expr::reflect::c15_bitfields::run_test,
        ^^expr::reflect::c16_sfinae::run_test,
        ^^expr::reflect::c17_methods::run_test,
        ^^expr::reflect::c18_access_context::run_test,
        ^^expr::reflect::c19_classification::run_test,
        ^^expr::reflect::c20_deprecations::run_test,
    };
    return functions;
}
} // namespace spec::tests
