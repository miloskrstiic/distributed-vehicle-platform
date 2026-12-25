//
// Created by milos on 25. 12. 2026..
//

#ifndef DVP_MOTOR_COMMAND_HPP
#define DVP_MOTOR_COMMAND_HPP

#include <dvp/rpm.hpp>

namespace dvp {
struct MotorCommand {
    // Zero requests a stop.
    Rpm target_rpm{};
};

struct MotorCommandLimits {
    // Inclusive bounds. A valid interval contains zero.
    Rpm min_target_rpm{};
    Rpm max_target_rpm{};
};

[[nodiscard]] bool areMotorCommandLimitsValid(MotorCommandLimits limits) noexcept;

// Rejects invalid limits and out-of-range targets without modifying the command.
[[nodiscard]] bool isMotorCommandValid(MotorCommand command, MotorCommandLimits limits) noexcept;
} // namespace dvp

#endif // DVP_MOTOR_COMMAND_HPP
