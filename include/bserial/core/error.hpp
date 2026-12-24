#pragma once

#include <stdexcept>

namespace bserial {

struct error : std::runtime_error {
    using std::runtime_error::runtime_error;
};

}
