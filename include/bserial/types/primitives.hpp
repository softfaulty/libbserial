#pragma once

#include <algorithm>
#include <array>
#include <bit>
#include <concepts>
#include <cstddef>

#include "bserial/core/buffer.hpp"
#include "bserial/core/error.hpp"
#include "bserial/core/reader.hpp"
#include "bserial/core/writer.hpp"

namespace bserial {

// avoiding long double because of padding
template <typename T>
concept primitive = std::integral<T> || std::same_as<T, std::byte> || std::same_as<T, float> ||
                    std::same_as<T, double>;

template <primitive T> void write(buffer& out, T value, std::endian order = std::endian::little) {
    auto bytes = std::bit_cast<std::array<std::byte, sizeof(T)>>(value);
    if (order != std::endian::native) {
        std::ranges::reverse(bytes);
    }

    write_bytes(out, bytes);
}

template <primitive T> T read(reader& in, std::endian order = std::endian::little) {
    auto pos = in.position();
    auto bytes = in.read_bytes(sizeof(T));

    if constexpr (std::same_as<T, bool>) {
        if (bytes[0] > std::byte{1}) {
            in.seek(pos);
            throw error("bserial: invalid bool");
        }
    }

    std::array<std::byte, sizeof(T)> tmp;

    if (order == std::endian::native) {
        std::ranges::copy(bytes, tmp.begin());
    } else {
        std::ranges::reverse_copy(bytes, tmp.begin());
    }

    return std::bit_cast<T>(tmp);
}

}
