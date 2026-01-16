#pragma once

#include "p2996-e10-StructOfArray.hpp"
#include "p2996-e15-CatTuple.hpp"
#include "p2996-e7-CommandLineParser.hpp"
#include "p2996-e8-Tuple.hpp"
#include "p2996-e9-Variant.hpp"

namespace p2996
{
// todo error: message : pointer into an object of consteval-only type is not a
//   constant expression unless it also has consteval-only type
consteval auto & get_test_functions()
{
    constexpr static std::array<std::pair<std::meta::info, std::meta::info>, 5>
        test_functions {
            std::make_pair(^^p2996::e7, ^^p2996::e7::parse_args_mock),
            std::make_pair(^^p2996::e8, ^^p2996::e8::test_tuple),
            std::make_pair(^^p2996::e9, ^^p2996::e9::print_variants),
            std::make_pair(^^p2996::e10, ^^p2996::e10::print_struct_of_arrays),
            std::make_pair(^^p2996::e15, ^^p2996::e15::test_cat_tuple),
        };
    return test_functions;
}

static void run_tests()
{
    template for(constexpr auto p :
        std::define_static_array(get_test_functions()))
    {
        // clang-format off
        [:p.first:]::[:p.second:]();
        // clang-format on
    }
}
} // namespace p2996

// clang-format off
// todo: crash meta:2333:24: Mangling declaration 'std::meta::__define_static::FixedArray'
//   `anonymous namespace'::MicrosoftCXXNameMangler::mangleTemplateArgValue`
// clang-format on
