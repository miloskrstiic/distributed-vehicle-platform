#include <dvp/motor_command.hpp>

namespace dvp {
bool areMotorCommandLimitsValid(const MotorCommandLimits limits) noexcept {
    return limits.min_target_rpm <= 0 && limits.max_target_rpm >= 0;
}

bool isMotorCommandValid(const MotorCommand command, const MotorCommandLimits limits) noexcept {
    return areMotorCommandLimitsValid(limits) && command.target_rpm >= limits.min_target_rpm &&
           command.target_rpm <= limits.max_target_rpm;
}
} // namespace dvp
