#ifndef DVP_COMMAND_FRESHNESS_HPP
#define DVP_COMMAND_FRESHNESS_HPP

#include <chrono>

namespace dvp {
[[nodiscard]] bool isCommandFresh(const std::chrono::milliseconds elapsed,
                                  const std::chrono::milliseconds timeout) noexcept;
}

#endif // DVP_COMMAND_FRESHNESS_HPP
