#include <meta>
#include <vector>

namespace expr::reflect::c15_bitfields
{
struct BitPacked
{
    unsigned int a : 3;
    unsigned int b : 5;
    unsigned int c : 8; // reaches 16 bits
    unsigned int   : 0; // force alignment
    unsigned int d : 1;
};

[[maybe_unused]]
static void run_test()
{
    consteval
    {
        constexpr auto info    = ^^BitPacked;
        auto           members = std::meta::nonstatic_data_members_of(
            info, std::meta::access_context::unchecked()
        );

        // Helper to find member by name
        auto get_member = [&](std::string_view name) {
            for(auto m : members)
            {
                if(std::meta::identifier_of(m) == name) return m;
            }
            throw "Member not found";
        };

        auto ma = get_member("a");
        auto mb = get_member("b");
        auto md = get_member("d");

        // 1. is_bit_field
        if(!std::meta::is_bit_field(ma)) throw "is_bit_field(a) failed";
        if(!std::meta::is_bit_field(mb)) throw "is_bit_field(b) failed";

        // 2. bit_width_of (width in bits) -> bit_size_of
        if(std::meta::bit_size_of(ma) != 3) throw "bit_size_of(a) != 3";
        if(std::meta::bit_size_of(mb) != 5) throw "bit_size_of(b) != 5";
        if(std::meta::bit_size_of(md) != 1) throw "bit_size_of(d) != 1";

        // 3. bit_offset_of (offset from start of struct in bits) ->
        // offset_of().total_bits() 'a' starts at 0
        if(std::meta::offset_of(ma).total_bits() != 0)
            throw "offset_of(a) != 0";
        // 'b' starts after 3 bits
        if(std::meta::offset_of(mb).total_bits() != 3)
            throw "offset_of(b) != 3";
    }
}
} // namespace expr::reflect::c15_bitfields
