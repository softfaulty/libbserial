#pragma once

#include <cstddef>
#include <span>
#include <stdexcept>

namespace bserial {

class reader {
public:
    explicit reader(std::span<const std::byte> bytes) : bytes_(bytes) {}

    std::size_t position() const {
        return pos_;
    }

    std::size_t remaining() const {
        return bytes_.size() - pos_;
    }

    void seek(std::size_t pos) {
        if (pos > bytes_.size()) {
            throw std::out_of_range("bserial: seek past end of input");
        }

        pos_ = pos;
    }

    std::span<const std::byte> read_bytes(std::size_t n) {
        if (n > remaining()) {
            throw std::out_of_range("bserial: read past end of input");
        }

        auto out = bytes_.subspan(pos_, n);
        pos_ += n;
        return out;
    }

private:
    std::span<const std::byte> bytes_;
    std::size_t pos_ = 0;
};

}
