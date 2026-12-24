#pragma once

#include <cstddef>
#include <limits>
#include <span>

#include "bserial/core/error.hpp"

namespace bserial {

struct limits {
    std::size_t depth = 128;
    // windows.h defines max as a macro for whatever reason
    std::size_t size = (std::numeric_limits<std::size_t>::max)();
};

class reader {
public:
    explicit reader(std::span<const std::byte> bytes, limits max = {}) : bytes_(bytes), max_(max) {}

    std::size_t position() const {
        return pos_;
    }

    std::size_t remaining() const {
        return bytes_.size() - pos_;
    }

    void seek(std::size_t pos) {
        if (pos > bytes_.size()) {
            throw error("bserial: seek past end of input");
        }

        pos_ = pos;
    }

    std::span<const std::byte> read_bytes(std::size_t n) {
        if (n > remaining()) {
            throw error("bserial: read past end of input");
        }

        auto out = bytes_.subspan(pos_, n);
        pos_ += n;
        return out;
    }

    const limits& limit() const {
        return max_;
    }

    reader nested() const {
        if (depth_ >= max_.depth) {
            throw error("bserial: nested too deep");
        }

        auto tmp = *this;
        ++tmp.depth_;
        return tmp;
    }

private:
    std::span<const std::byte> bytes_;
    limits max_;
    std::size_t depth_ = 0;
    std::size_t pos_ = 0;
};

}
