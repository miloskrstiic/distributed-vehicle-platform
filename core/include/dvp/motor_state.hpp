#ifndef DVP_MOTOR_STATE_HPP
#define DVP_MOTOR_STATE_HPP

#include <dvp/rpm.hpp>
#include <optional>

namespace dvp {
struct MotorState {
    // An absent value means feedback is unavailable. Zero is a reported measurement.
    std::optional<Rpm> measured_rpm{};
};
} // namespace dvp

#endif // DVP_MOTOR_STATE_HPP
