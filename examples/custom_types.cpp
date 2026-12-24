#include <bit>
#include <cstdint>
#include <iostream>
#include <string>
#include <tuple>
#include <utility>

#include "bserial/bserial.hpp"

struct point {
    float x, y;
};

template <> inline constexpr auto bserial::fields<point> = std::tuple(&point::x, &point::y);

class data {
    std::uint32_t id_ = 0;
    std::string name_;
    point pos_{};

public:
    data() = default;

    data(std::uint32_t id, std::string name, point pos)
        : id_(id), name_(std::move(name)), pos_(pos) {}

    const std::string& name() const {
        return name_;
    }

    static constexpr auto fields = std::tuple(&data::id_, &data::name_, &data::pos_);
};

int main() {
    data input{1, "example", {1.0f, 2.0f}};
    auto bytes = bserial::serialize(input);

    bserial::limits max{.depth = 8, .size = 1024};
    auto output = bserial::deserialize<data>(bytes, std::endian::little, max);

    std::cout << output.name() << '\n';

    bytes.pop_back();

    try {
        bserial::deserialize<data>(bytes, std::endian::little, max);
    } catch (const bserial::error& e) {
        std::cout << e.what() << '\n';
    }
}
