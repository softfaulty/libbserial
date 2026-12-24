#include <array>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

#include "bserial/bserial.hpp"

int main() {
    std::vector<std::int32_t> numbers{1, 2, 3};
    std::array<float, 2> values{1.5f, 2.5f};

    bserial::buffer out;
    bserial::write(out, numbers);
    bserial::write(out, values);
    bserial::write(out, "example");

    bserial::reader in(out);
    auto a = bserial::read<decltype(numbers)>(in);
    auto b = bserial::read<decltype(values)>(in);
    auto c = bserial::read<std::string>(in);

    std::cout << a.size() << " " << b[0] << " " << c << '\n';
}
