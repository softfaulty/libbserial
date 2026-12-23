#pragma once

#include <concepts>
#include <cstddef>
#include <cstring>
#include <span>
#include <stdexcept>

#include "bserial/core/buffer.hpp"
#include "bserial/core/reader.hpp"
#include "bserial/core/writer.hpp"

namespace bserial {

// avoiding long double because of padding
template <typename T>
concept primitive = std::integral<T> || std::same_as<T, float> || std::same_as<T, double>;

template <primitive T> void write(buffer& out, T value) {
    write_bytes(out, std::as_bytes(std::span(&value, 1)));
}

template <primitive T> T read(reader& in) {
    const auto start = in.position();
    const auto bytes = in.read_bytes(sizeof(T));

    if constexpr (std::same_as<T, bool>) {
        if (bytes[0] > std::byte{1}) {
            in.seek(start);
            throw std::runtime_error("bserial: invalid bool");
        }
    }

    T value;
    std::memcpy(&value, bytes.data(), sizeof(T));
    return value;
}

}
