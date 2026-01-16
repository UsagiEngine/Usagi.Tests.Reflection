#include <meta>
#include <string>

namespace expr::reflect::c2_splice_expr
{
struct Data
{
    int         id;
    std::string name;
};

[[maybe_unused]]
static void run_test()
{
    Data d { 101, "Test" };

    // Case 1: Member Access Splice
    // Syntax: obj.[: info :]
    constexpr auto mem_id   = ^^Data::id;
    constexpr auto mem_name = ^^Data::name;

    d.[:mem_id:] = 202;
    if(d.id != 202) throw "Lvalue splice assignment failed";

    // Case 2: Pointer Member Access
    // Syntax: ptr->[: info :]
    Data * ptr        = &d;
    ptr->[:mem_name:] = "Updated";
    if(d.name != "Updated") throw "Pointer member splice failed";

    // Case 3: Splicing Values (Constant Expressions)
    // P2996 allows extracting values from constant expressions reflected as
    // values.
    [[maybe_unused]]
    constexpr int val = 55;
    [[maybe_unused]]
    constexpr auto val_info = ^^val;
    // Note: Check specific wording support for value-splicing in your fork.
    // Some implementations require value_of<T>(info).
    // int x = [: val_info :];
}
} // namespace expr::reflect::c2_splice_expr
