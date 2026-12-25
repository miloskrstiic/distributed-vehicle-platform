#ifndef DVP_RPM_HPP
#define DVP_RPM_HPP

#include <cstdint>

namespace dvp {
// Whole revolutions per minute at the drive output shaft.
// Positive and negative values correspond to forward and reverse motion, respectively.
using Rpm = std::int32_t;
} // namespace dvp

#endif // DVP_RPM_HPP
