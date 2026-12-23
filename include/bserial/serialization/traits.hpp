#pragma once

#include <tuple>
#include <type_traits>

namespace bserial {

template <typename T> inline constexpr auto fields = std::tuple<>{};

template <typename T>
    requires(std::tuple_size<std::remove_cvref_t<decltype(T::fields)>>::value > 0)
inline constexpr auto fields<T> = T::fields;

template <typename T>
concept has_fields = std::tuple_size<std::remove_cvref_t<decltype(fields<T>)>>::value > 0;

}
