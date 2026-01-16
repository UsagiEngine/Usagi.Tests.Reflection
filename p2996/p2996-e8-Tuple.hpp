#pragma once

#include <cassert>
#include <meta>

namespace p2996::e8
{
template <typename... Ts>
struct Tuple
{
    struct storage;
    consteval { define_aggregate(^^storage, { data_member_spec(^^Ts)... }); }
    storage data;

    Tuple()
        : data { }
    {
    }

    Tuple(const Ts &... vs)
        : data { vs... }
    {
    }
};

consteval std::meta::info get_nth_nsdm(std::meta::info r, std::size_t n)
{
    return std::meta::nonstatic_data_members_of(
        r, std::meta::access_context::current()
    )[n];
}
} // namespace p2996::e8

template <typename... Ts>
struct std::tuple_size<p2996::e8::Tuple<Ts...>>
    : integral_constant<size_t, sizeof...(Ts)>
{
};

template <std::size_t I, typename... Ts>
struct std::tuple_element<I, p2996::e8::Tuple<Ts...>>
{
    static constexpr std::array types = { ^^Ts... };
    using type                        = [:types[I]:];
};

namespace p2996::e8
{
template <std::size_t I, typename... Ts>
constexpr auto get(p2996::e8::Tuple<Ts...> & t) noexcept
    -> std::tuple_element_t<I, p2996::e8::Tuple<Ts...>> &
{
    return t.data.[:p2996::e8::get_nth_nsdm(^^decltype(t.data), I):];
}

template <std::size_t I, typename... Ts>
constexpr auto get(const p2996::e8::Tuple<Ts...> & t) noexcept
    -> const std::tuple_element_t<I, p2996::e8::Tuple<Ts...>> &
{
    return t.data.[:p2996::e8::get_nth_nsdm(^^decltype(t.data), I):];
}

template <std::size_t I, typename... Ts>
constexpr auto get(p2996::e8::Tuple<Ts...> && t) noexcept
    -> std::tuple_element_t<I, p2996::e8::Tuple<Ts...>> &&
{
    return std::move(t).data.[:p2996::e8::get_nth_nsdm(^^decltype(t.data), I):];
}

static void test_tuple()
{
    // type defined via define_aggregate cannot be constexpr
    Tuple t { 1, 'c', 3.14 };
    assert(get<0>(t) == 1);
    assert(get<1>(t) == 'c');
    assert(get<2>(t) == 3.14);
}
} // namespace p2996::e8
