<!-- this is ai slop but it'll do for now -->
<h1 align="center">libbserial</h1>

<p align="center">
  <img alt="C++20" src="https://img.shields.io/badge/C%2B%2B-20-bba3ff?style=flat-square&labelColor=242334">
  <img alt="header only" src="https://img.shields.io/badge/header_only-96e6cc?style=flat-square">
  <img alt="version 0.1.0" src="https://img.shields.io/badge/version-0.1.0-ffb6ca?style=flat-square&labelColor=242334">
</p>

<p align="center">
  <a href="#setup">setup</a> ·
  <a href="docs/serialization.md">docs</a> ·
  <a href="examples/">examples</a>
</p>

libbserial is a small binary serialization library for C++20.

list the members you want to save in `fields`. libbserial reads them back in the same order.

```cpp
#include <bserial/bserial.hpp>
#include <cstdint>
#include <iostream>
#include <string>
#include <tuple>

struct message {
    std::uint16_t id;
    std::string text;

    static constexpr auto fields = std::tuple(&message::id, &message::text);
};

int main() {
    message input{0x1234, "hi"};

    auto bytes = bserial::serialize(input);
    auto output = bserial::deserialize<message>(bytes);

    std::cout << output.text << '\n';
}
```

`bytes` is a `std::vector<std::byte>`. in this example it's [12 bytes](docs/serialization.md#byte-layout), including the length of the string.

## setup

add `include/` to your include path and use `#include <bserial/bserial.hpp>`. there's nothing to link.

to run [basic.cpp](examples/basic.cpp) from the repo root

```sh
c++ -std=c++20 -Iinclude examples/basic.cpp -o example
./example
```

## examples

the examples build with GCC and Clang on Linux, MSVC on Windows and Apple Clang on macOS.

| file                                          | covers                                             |
| --------------------------------------------- | -------------------------------------------------- |
| [basic.cpp](examples/basic.cpp)               | serialize a struct and read it back                |
| [containers.cpp](examples/containers.cpp)     | write several values to the same buffer            |
| [custom_types.cpp](examples/custom_types.cpp) | private members, external types and error handling |

[supported types](docs/serialization.md#supported-types) · [fields](docs/serialization.md#fields) · [buffers](docs/serialization.md#buffers) · [limits and errors](docs/serialization.md#limits-and-errors)

## License

[MIT](LICENSE)
