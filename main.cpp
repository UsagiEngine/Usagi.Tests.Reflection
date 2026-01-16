#include "bloomberg/b-issue-120-meta-mangling.hpp"
#include "p2996/p2996-example-tests.hpp"

int main(int argc, const char * argv[])
{
    // p2996::run_tests();
    bissues::n120::test_func();
}

#include <iostream>

#include "spec/registry.h"

int main()
{
    std::cout << "Running P2996 Reflection Test Suite..." << std::endl;

    constexpr auto tests = spec::tests::get_test_functions();

    // Expand the test list and invoke them
    template for(constexpr auto test_fn : tests)
    {
        // Splice the function info to call it
        [:test_fn:]();
        std::cout << "  Passed: " << std::meta::identifier_of(test_fn)
                  << std::endl;
    }

    std::cout << "All tests passed." << std::endl;
    return 0;
}
