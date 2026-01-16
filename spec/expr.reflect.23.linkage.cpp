#include <meta>

namespace expr::reflect::c23_linkage
{
inline void inline_func()
{
}

static void static_func()
{
}

constexpr int const_val = 10;

struct S
{
    static int static_mem;
};

[[maybe_unused]]
static void run_test()
{
    consteval
    {
        [[maybe_unused]]
        constexpr auto i_func = ^^inline_func;
        [[maybe_unused]]
        constexpr auto s_func = ^^static_func;
        [[maybe_unused]]
        constexpr auto c_val = ^^const_val;
        [[maybe_unused]]
        constexpr auto s_mem = ^^S::static_mem;

        // 1. is_inline
        // Shio: is_inline not present in this implementation's meta header
        // if(!std::meta::is_inline(i_func)) throw "is_inline failed";
        // if(std::meta::is_inline(s_func)) throw "static func reported as
        // inline";

        // 2. has_static_storage_duration
        if(!std::meta::has_static_storage_duration(c_val))
            throw "constexpr var missing static storage";
        if(!std::meta::has_static_storage_duration(s_mem))
            throw "static member missing static storage";

        // 3. Linkage (Internal vs External)
        // static_func is namespace-scope static -> Internal Linkage
        if(!std::meta::has_internal_linkage(s_func))
            throw "static func missing internal linkage";
        if(std::meta::has_external_linkage(s_func))
            throw "static func reported external linkage";

        // inline_func is External (usually, unless static inline)
        if(!std::meta::has_external_linkage(i_func))
            throw "inline func missing external linkage";
    }
}
} // namespace expr::reflect::c23_linkage
