#include <meta>
#include <string>
#include <vector>
#include <array>

namespace expr::reflect::p1306_expansion
{
struct User
{
    int         id    = 1;
    float       score = 95.5f;
    std::string name  = "Alice";
};

// A helper to perform "tuple-like" iteration over a struct
template <typename T>
void check_struct_values(const T & obj)
{
    // Shio: Convert vector to array via consteval to support template for expansion
    constexpr auto members = []() consteval {
        auto vec = std::meta::nonstatic_data_members_of(^^T, std::meta::access_context::unchecked());
        std::array<std::meta::info, 3> arr = { vec[0], vec[1], vec[2] }; // Hardcoded size for test
        return arr;
    }();

    int field_count = 0;

    // P1306: template for expansion
    template for(constexpr auto member : members)
    {
        // Access the member value on the object
        // obj.[: member :]
        const auto & val = obj.[:member:];

        if constexpr(std::meta::identifier_of(member) == "id")
        {
            if(val != 1) throw "Expansion: id mismatch";
        }
        else if constexpr(std::meta::identifier_of(member) == "score")
        {
            if(val != 95.5f) throw "Expansion: score mismatch";
        }
        else if constexpr(std::meta::identifier_of(member) == "name")
        {
            if(val != "Alice") throw "Expansion: name mismatch";
        }

        field_count++;
    }

    if(field_count != 3) throw "Expansion: Incorrect loop count";
}

[[maybe_unused]] static void run_test()
{
    User u;
    check_struct_values(u);
}
} // namespace expr::reflect::p1306_expansion
