#pragma once

#include <bit>
#include <cstddef>
#include <span>

#include "bserial/core/buffer.hpp"
#include "bserial/core/error.hpp"
#include "bserial/core/reader.hpp"
#include "bserial/types/containers.hpp"
#include "bserial/types/primitives.hpp"
#include "bserial/types/strings.hpp"
#include "bserial/types/structs.hpp"

namespace bserial {

template <typename T> buffer serialize(const T& value, std::endian order = std::endian::little) {
    buffer out;
    write(out, value, order);
    return out;
}

template <typename T>
T deserialize(std::span<const std::byte> bytes, std::endian order = std::endian::little,
              limits max = {}) {
    reader in(bytes, max);
    auto value = read<T>(in, order);

    if (in.remaining()) {
        throw error("bserial: trailing bytes after value");
    }

    return value;
}

}
