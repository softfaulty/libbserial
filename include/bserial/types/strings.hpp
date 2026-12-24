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

inline void write(buffer& out, std::span<const std::byte> bytes,
                  std::endian order = std::endian::little) {
    // we need to do this because writing the size MIGHT invalidate bytes
    buffer tmp;
    if (detail::overlaps(out, bytes)) {
        tmp.assign(bytes.begin(), bytes.end());
        bytes = tmp;
    }

    write(out, std::uint64_t{bytes.size()}, order);
    write_bytes(out, bytes);
}

inline void write(buffer& out, std::string_view text, std::endian order = std::endian::little) {
    write(out, std::as_bytes(std::span(text)), order);
}

namespace detail {

inline std::span<const std::byte> read_sized(reader& in, std::endian order) {
    auto tmp = in;
    auto size = read<std::uint64_t>(tmp, order);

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

template <std::same_as<buffer> T> T read(reader& in, std::endian order = std::endian::little) {
    auto bytes = detail::read_sized(in, order);
    return {bytes.begin(), bytes.end()};
}

template <std::same_as<std::string> T> T read(reader& in, std::endian order = std::endian::little) {
    auto bytes = detail::read_sized(in, order);
    return {reinterpret_cast<const char*>(bytes.data()), bytes.size()};
}

}
