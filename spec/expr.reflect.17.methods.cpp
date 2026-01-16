#include <meta>

namespace expr::reflect::c17_methods
{
struct Calculator
{
    int multiplier = 2;

    int add(int a, int b) { return (a + b) * multiplier; }

    int sub(int a, int b) { return (a - b) * multiplier; }
};

[[maybe_unused]]
static void run_test()
{
    Calculator calc;
    calc.multiplier = 10;

    constexpr auto info_add = ^^Calculator::add;
    constexpr auto info_sub = ^^Calculator::sub;

    // 1. Direct Splice Call
    // Syntax: object . [: reflection :] ( args... )
    int res_add = calc.[:info_add:](3, 2); // (3+2)*10 = 50
    int res_sub = calc.[:info_sub:](3, 2); // (3-2)*10 = 10

    if(res_add != 50) throw "Member splice 'add' failed";
    if(res_sub != 10) throw "Member splice 'sub' failed";

    // 2. Splice via Pointer
    Calculator * ptr     = &calc;
    int          res_ptr = ptr->[:info_add:](5, 5); // (5+5)*10 = 100
    if(res_ptr != 100) throw "Pointer member splice failed";
}
} // namespace expr::reflect::c17_methods
