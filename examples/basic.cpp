#include <cstdint>
#include <iostream>
#include <string>
#include <tuple>

#include "bserial/bserial.hpp"

struct data {
    std::uint32_t id;
    std::string name;

    static constexpr auto fields = std::tuple(&data::id, &data::name);
};

int main() {
    data input{1, "example"};

    auto bytes = bserial::serialize(input);
    auto output = bserial::deserialize<data>(bytes);

    std::cout << output.id << " " << output.name << '\n';
}
