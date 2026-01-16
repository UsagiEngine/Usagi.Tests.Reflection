#include <array>
#include <cstddef>
#include <meta>

namespace expr::reflect::c10_layout
{
struct Packed
{
    char   a;
    int    b;
    double c;
};

[[maybe_unused]]
static void run_test()
{
    constexpr auto info = ^^Packed;

    // Shio: Use consteval lambda to retrieve offsets.
    // This avoids persisting 'std::vector' (from nonstatic_data_members_of) in
    // a constexpr variable.
    constexpr auto offsets = []() consteval {
        auto members = std::meta::nonstatic_data_members_of(
            info, std::meta::access_context::unchecked()
        );
        auto to_size = [](auto off) {
            return static_cast<std::size_t>(off.bytes);
        };
        return std::array<std::size_t, 3> {
            to_size(std::meta::offset_of(members[0])),
            to_size(std::meta::offset_of(members[1])),
            to_size(std::meta::offset_of(members[2]))
        };
    }();

    // 1. Size & Alignment
    if(std::meta::size_of(info) != sizeof(Packed)) throw "size_of mismatch";
    if(std::meta::alignment_of(info) != alignof(Packed))
        throw "alignment_of mismatch";

    // 2. Offsets
    // members[0] is 'a'
    if(offsets[0] != offsetof(Packed, a)) throw "offset_of(a) mismatch";

    // members[1] is 'b' (likely offset 4 due to padding)
    if(offsets[1] != offsetof(Packed, b)) throw "offset_of(b) mismatch";

    // members[2] is 'c'
    if(offsets[2] != offsetof(Packed, c)) throw "offset_of(c) mismatch";
}
} // namespace expr::reflect::c10_layout
