#pragma once

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <vector>

#include "bserial/core/buffer.hpp"
#include "bserial/core/error.hpp"
#include "bserial/core/reader.hpp"
#include "bserial/serialization/traits.hpp"
#include "bserial/types/primitives.hpp"
#include "bserial/types/strings.hpp"

namespace bserial {

namespace detail {

template <typename T> inline constexpr bool is_vector = false;
template <typename T> inline constexpr bool is_vector<std::vector<T>> = true;
template <> inline constexpr bool is_vector<buffer> = false; // already handled in strings.hpp

template <typename T> inline constexpr bool is_array = false;
template <typename T, std::size_t N> inline constexpr bool is_array<std::array<T, N>> = N > 0;

}

template <typename T>
    requires detail::is_vector<std::vector<T>>
void write(buffer& out, const std::vector<T>& items, std::endian order = std::endian::little);

template <has_fields T>
void write(buffer& out, const T& value, std::endian order = std::endian::little);

template <typename T, std::size_t N>
    requires(N > 0)
void write(buffer& out, const std::array<T, N>& items, std::endian order = std::endian::little) {
    for (const auto& item : items) {
        write(out, item, order);
    }
}

template <typename T>
    requires detail::is_vector<std::vector<T>>
void write(buffer& out, const std::vector<T>& items, std::endian order) {
    write(out, std::uint64_t{items.size()}, order);

    for (const T& item : items) {
        write(out, item, order);
    }
}

template <typename T>
    requires detail::is_array<T>
T read(reader& in, std::endian order = std::endian::little) {
    auto tmp = in;
    T items;

    for (auto& item : items) {
        item = read<typename T::value_type>(tmp, order);
    }

    in = tmp;
    return items;
}

template <typename T>
    requires detail::is_vector<T>
T read(reader& in, std::endian order = std::endian::little) {
    using item = typename T::value_type;
    constexpr auto min_size = primitive<item> ? sizeof(item) : 1;

    auto tmp = in.nested();
    auto count = read<std::uint64_t>(tmp, order);

    if (count > tmp.remaining() / min_size) {
        throw error("bserial: count past end of input");
    }

    if (count > tmp.limit().size) {
        throw error("bserial: count over the limit");
    }

    T items;

    // probably shouldn't trust the size of nested containers here
    if constexpr (primitive<item>) {
        items.reserve(static_cast<std::size_t>(count));
    }

    for (std::uint64_t i = 0; i < count; ++i) {
        items.push_back(read<item>(tmp, order));
    }

    in.seek(tmp.position());
    return items;
}

}
