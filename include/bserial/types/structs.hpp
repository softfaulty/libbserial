#pragma once

#include <bit>
#include <tuple>
#include <type_traits>

#include "bserial/core/buffer.hpp"
#include "bserial/core/reader.hpp"
#include "bserial/serialization/traits.hpp"
#include "bserial/types/containers.hpp"
#include "bserial/types/primitives.hpp"
#include "bserial/types/strings.hpp"

namespace bserial {

template <has_fields T> void write(buffer& out, const T& value, std::endian order) {
    std::apply([&](auto... field) { (write(out, value.*field, order), ...); }, fields<T>);
}

template <has_fields T> T read(reader& in, std::endian order = std::endian::little) {
    auto tmp = in;
    T value{};

    auto read_field = [&](auto& field) {
        using type = std::remove_reference_t<decltype(field)>;
        field = read<type>(tmp, order);
    };

    std::apply([&](auto... field) { (read_field(value.*field), ...); }, fields<T>);

    in = tmp;
    return value;
}

}
