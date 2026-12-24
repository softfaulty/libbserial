<!-- this is ai slop but it'll do for now -->

[← libbserial](../README.md) / serialization

# serialization

if the whole buffer is one value, use `serialize` and `deserialize<T>`. if you're deciding what goes into the buffer as you go, use [`write` and `read<T>`](#buffers).

```cpp
auto bytes = bserial::serialize(std::uint32_t{42});
auto value = bserial::deserialize<std::uint32_t>(bytes);
```

you supply the type when reading because there's no type information in the buffer. for example, those same four bytes could also be read as a float. libbserial has no way of knowing which one you meant.

## byte layout

here's the [README example](../README.md) broken down by offset. the id is a `std::uint16_t` and the text is a `std::string`.

| offset  | bytes   | what they mean             |
| :------ | :------ | :------------------------- |
| `00–01` | `34 12` | the id, `0x1234`           |
| `02`    | `02`    | the string is 2 bytes long |
| `03–04` | `68 69` | `hi`                       |

strings and buffers store a byte count. vectors store an element count. both use unsigned LEB128, which takes 1 to 10 bytes for a `std::uint64_t`. each byte holds 7 bits, starting with the least significant bits. the high bit means another byte follows.

counts from 0 to 127 fit in one byte. 128 is `80 01` and 300 is `ac 02`. the reader rejects counts that exceed 64 bits or use more bytes than necessary.

little endian is the default. to use big endian, pass the same order both ways.

```cpp
auto bytes = bserial::serialize(std::uint16_t{0x1234}, std::endian::big);
auto id = bserial::deserialize<std::uint16_t>(bytes, std::endian::big);
```

that gives you `12 34`. changing byte order leaves length prefixes and string contents unchanged.

## supported types

| type                                             | what gets written                                                              |
| ------------------------------------------------ | ------------------------------------------------------------------------------ |
| integers, `bool`, `std::byte`, `float`, `double` | `sizeof(T)` bytes                                                              |
| `std::string`, `bserial::buffer`                 | byte count, then the bytes                                                     |
| `std::vector<T>`                                 | element count, then each element                                               |
| `std::array<T, N>`                               | just the elements, since you already know `N`. `N` has to be greater than zero |
| structs and classes                              | each member listed in `fields`, in order                                       |

use fixed-width integers like `std::uint32_t` if the same file needs to work on different platforms. the size of `long` can vary.

you can also write a `std::string_view` or a `std::span<const std::byte>` and read it back as a `std::string` or `bserial::buffer`.

strings store the bytes as supplied, including embedded zeros, with no extra null terminator. `long double` isn't supported.

## fields

```cpp
struct point {
    float x, y;

    static constexpr auto fields = std::tuple(&point::x, &point::y);
};
```

only the members in the tuple get written. the order in the tuple matters even if you never change the struct itself. swap `x` and `y` here and old files will still load, just with the coordinates flipped.

if the type comes from another library, leave its definition alone and specialize `bserial::fields` before you use it. here's the same example with the tuple outside the struct.

```cpp
struct point {
    float x, y;
};

template <>
inline constexpr auto bserial::fields<point> = std::tuple(&point::x, &point::y);
```

for a class you own, a public `static constexpr auto fields` can list private members. reading starts with `T{}` and assigns each field, so the type needs to be default constructible and the listed members need to be writable.

the tuple needs at least one member. any members you leave out keep the values they had after `T{}`. see [custom_types.cpp](../examples/custom_types.cpp).

## buffers

`deserialize<T>()` expects exactly one value. if you've got several things in the same buffer, use a reader so you can pick up where you left off.

```cpp
bserial::buffer bytes;
bserial::write(bytes, std::uint16_t{7});
bserial::write(bytes, "hello");

bserial::reader in(bytes);
auto id = bserial::read<std::uint16_t>(in);
auto text = bserial::read<std::string>(in);
```

after the first read, `in.position()` is 2. after the string it's 8 (2 + 1 + 5), and `in.remaining()` is 0. use `in.seek(0)` to start over.

the reader and any spans returned by `read_bytes` borrow the original storage. keep the buffer alive and avoid resizing it while you're using them.

### raw bytes

```cpp
bserial::buffer data{std::byte{0xab}, std::byte{0xcd}};
bserial::buffer bytes;

bserial::write(bytes, data);
bserial::write_bytes(bytes, data);

bserial::reader in(bytes);
auto copy = bserial::read<bserial::buffer>(in);
auto view = in.read_bytes(2);
```

the first write takes 3 bytes. the second takes 2 because you already know how many to read. `copy` owns its bytes and `view` points into `bytes`.

## limits and errors

if you're reading someone else's data, you can limit how big each string, buffer or vector can get. exceeding a limit throws `bserial::error`.

```cpp
bserial::limits max{.depth = 8, .size = 1024};

try {
    auto output = bserial::deserialize<message>(bytes, std::endian::little, max);
    std::cout << output.text << '\n';
} catch (const bserial::error& e) {
    std::cerr << e.what() << '\n';
}
```

| setting | applies to                                      | default               |
| ------- | ----------------------------------------------- | --------------------- |
| `depth` | levels of nested vectors                        | `128`                 |
| `size`  | bytes per string or buffer, elements per vector | maximum `std::size_t` |

with the settings above, a vector can hold 1024 strings of 1024 bytes **each**. `size` applies per value.

the snippet above uses `message` and `bytes` from the README. to use the same limits for several reads, construct the reader with `bserial::reader in(bytes, max);`.

`depth` counts nested vectors. a `std::vector<std::vector<int>>` with one inner vector needs a depth of 2. structs, arrays and `bserial::buffer` don't add a level.

| if you get                                              | check                                                                     |
| ------------------------------------------------------- | ------------------------------------------------------------------------- |
| `trailing bytes after value`                            | did you write several values and only deserialize the first one?          |
| `read past end of input`                                | is the input complete, and are you reading the right field widths?        |
| `length past end of input` or `count past end of input` | check the byte order and where the length prefix starts                   |
| `invalid bool`                                          | the byte at this position should be 0 or 1                                |
| `nested too deep`                                       | check how many vectors you're reading inside one another                  |
| `length over the limit` or `count over the limit`       | check the string or buffer length in bytes, or the vector's element count |

`bserial::error` derives from `std::runtime_error`. these checks catch malformed input, but a successful read alone can't tell you whether the writer used the same field order.
