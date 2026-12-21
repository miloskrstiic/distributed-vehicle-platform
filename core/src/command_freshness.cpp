#include <dvp/command_freshness.hpp>

namespace dvp {
[[nodiscard]] bool isCommandFresh(const std::chrono::milliseconds elapsed,
                                  const std::chrono::milliseconds timeout) noexcept {
    return elapsed >= std::chrono::milliseconds::zero() && elapsed < timeout;
}
} // namespace dvp