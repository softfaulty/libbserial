#pragma once

#include <cstddef>
#include <cstring>
#include <functional>
#include <span>
#include <stdexcept>

#include "bserial/core/buffer.hpp"

namespace bserial {

inline void write_bytes(buffer& out, std::span<const std::byte> bytes) {
    if (bytes.empty()) {
        return;
    }

    const auto size = out.size();
    if (bytes.size() > out.max_size() - size) {
        throw std::length_error("bserial: buffer too large");
    }

    const auto* data = out.data();
    const auto* src = bytes.data();

    // save the offset just in case the resize moves the buffer
    const auto less = std::less<>{};
    bool internal = !less(src, data) && less(src, data + size);
    auto offset = internal ? src - data : 0;

    out.resize(size + bytes.size());

    if (internal) {
        src = out.data() + offset;
    }

    std::memmove(out.data() + size, src, bytes.size());
}

}
