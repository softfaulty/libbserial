#pragma once

#include <bit>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <span>
#include <string>
#include <string_view>

#include "bserial/core/buffer.hpp"
#include "bserial/core/error.hpp"
#include "bserial/core/reader.hpp"
#include "bserial/core/writer.hpp"
#include "bserial/types/primitives.hpp"

namespace bserial {

namespace detail {

inline void write_length(buffer& out, std::uint64_t size) {
    while (size >= 0x80) {
        out.push_back(static_cast<std::byte>((size & 0x7f) | 0x80));
        size >>= 7;
    }

    out.push_back(static_cast<std::byte>(size));
}

inline std::uint64_t read_length(reader& in) {
    std::uint64_t size = 0;
    unsigned shift = 0;

    while (true) {
        auto byte = std::to_integer<std::uint64_t>(in.read_bytes(1)[0]);

        // we only have one bit left at this point
        if (shift == 63 && byte > 1) {
            throw error("bserial: length overflow");
        }

        size |= (byte & 0x7f) << shift;

        if (byte < 0x80) {
            if (shift && !byte) {
                throw error("bserial: non-minimal length");
            }

            return size;
        }

        shift += 7;
    }
}

inline std::span<const std::byte> read_sized(reader& in) {
    auto tmp = in;
    auto size = read_length(tmp);

    if (size > tmp.remaining()) {
        throw error("bserial: length past end of input");
    }

    if (size > tmp.limit().size) {
        throw error("bserial: length over the limit");
    }

    auto bytes = tmp.read_bytes(static_cast<std::size_t>(size));
    in = tmp;
    return bytes;
}

}

inline void write(buffer& out, std::span<const std::byte> bytes,
                  std::endian = std::endian::little) {
    // we need to do this because writing the size MIGHT invalidate bytes
    buffer tmp;
    if (detail::overlaps(out, bytes)) {
        tmp.assign(bytes.begin(), bytes.end());
        bytes = tmp;
    }

    detail::write_length(out, bytes.size());
    write_bytes(out, bytes);
}

inline void write(buffer& out, std::string_view text, std::endian = std::endian::little) {
    write(out, std::as_bytes(std::span(text)));
}

template <std::same_as<buffer> T> T read(reader& in, std::endian = std::endian::little) {
    auto bytes = detail::read_sized(in);
    return {bytes.begin(), bytes.end()};
}

template <std::same_as<std::string> T> T read(reader& in, std::endian = std::endian::little) {
    auto bytes = detail::read_sized(in);
    return {reinterpret_cast<const char*>(bytes.data()), bytes.size()};
}

}
