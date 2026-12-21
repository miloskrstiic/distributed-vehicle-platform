#pragma once

#include <chrono>

namespace dvp {
    [[nodiscard]] bool isCommandFresh(const std::chrono::milliseconds elapsed,
                                      const std::chrono::milliseconds timeout) noexcept;
}