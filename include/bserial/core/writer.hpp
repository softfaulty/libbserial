#pragma once

#include <cstddef>
#include <cstring>
#include <functional>
#include <span>
#include <stdexcept>

#include "bserial/core/buffer.hpp"

namespace bserial {

namespace detail {

inline bool overlaps(const buffer& out, std::span<const std::byte> bytes) {
    const auto less = std::less<>{};
    return !less(bytes.data(), out.data()) && less(bytes.data(), out.data() + out.size());
}

}

inline void write_bytes(buffer& out, std::span<const std::byte> bytes) {
    if (bytes.empty()) {
        return;
    }

    const auto size = out.size();
    if (bytes.size() > out.max_size() - size) {
        throw std::length_error("bserial: buffer too large");
    }

    const auto* src = bytes.data();

    // save the offset just in case the resize moves the buffer
    bool internal = detail::overlaps(out, bytes);
    auto offset = internal ? src - out.data() : 0;

    out.resize(size + bytes.size());

    if (internal) {
        src = out.data() + offset;
    }

    std::memmove(out.data() + size, src, bytes.size());
}

}
