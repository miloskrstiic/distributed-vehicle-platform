#include <dvp/motor_command.hpp>
#include <dvp/motor_state.hpp>
#include <gtest/gtest.h>
#include <limits>

namespace {
constexpr dvp::MotorCommandLimits asymmetric_limits{-120, 300};
}

TEST(MotorCommandTest, DefaultCommandRequestsStop) {
    const dvp::MotorCommand command;
    EXPECT_EQ(command.target_rpm, 0);
    EXPECT_TRUE(dvp::isMotorCommandValid(command, asymmetric_limits));
}

TEST(MotorCommandTest, AcceptsForwardAndReverseTargets) {
    EXPECT_TRUE(dvp::isMotorCommandValid({180}, asymmetric_limits));
    EXPECT_TRUE(dvp::isMotorCommandValid({-60}, asymmetric_limits));
}

TEST(MotorCommandTest, AcceptsBothInclusiveLimits) {
    EXPECT_TRUE(dvp::isMotorCommandValid({-120}, asymmetric_limits));
    EXPECT_TRUE(dvp::isMotorCommandValid({300}, asymmetric_limits));
}

TEST(MotorCommandTest, RejectsTargetsJustOutsideBothLimits) {
    EXPECT_FALSE(dvp::isMotorCommandValid({-121}, asymmetric_limits));
    EXPECT_FALSE(dvp::isMotorCommandValid({301}, asymmetric_limits));
}

TEST(MotorCommandTest, HandlesExtremeRepresentableTargets) {
    constexpr auto min_rpm = std::numeric_limits<dvp::Rpm>::min();
    constexpr auto max_rpm = std::numeric_limits<dvp::Rpm>::max();
    EXPECT_FALSE(dvp::isMotorCommandValid({min_rpm}, asymmetric_limits));
    EXPECT_FALSE(dvp::isMotorCommandValid({max_rpm}, asymmetric_limits));
    EXPECT_TRUE(dvp::isMotorCommandValid({min_rpm}, {min_rpm, max_rpm}));
    EXPECT_TRUE(dvp::isMotorCommandValid({max_rpm}, {min_rpm, max_rpm}));
}

TEST(MotorCommandTest, DefaultLimitsPermitOnlyStop) {
    const dvp::MotorCommandLimits limits;
    EXPECT_TRUE(dvp::areMotorCommandLimitsValid(limits));
    EXPECT_TRUE(dvp::isMotorCommandValid({}, limits));
    EXPECT_FALSE(dvp::isMotorCommandValid({1}, limits));
    EXPECT_FALSE(dvp::isMotorCommandValid({-1}, limits));
}

TEST(MotorCommandTest, RejectsLimitsThatExcludeZeroOrAreInverted) {
    EXPECT_FALSE(dvp::areMotorCommandLimitsValid({1, 300}));
    EXPECT_FALSE(dvp::areMotorCommandLimitsValid({-120, -1}));
    EXPECT_FALSE(dvp::areMotorCommandLimitsValid({300, -120}));
    EXPECT_FALSE(dvp::isMotorCommandValid({1}, {1, 300}));
    EXPECT_FALSE(dvp::isMotorCommandValid({-1}, {-120, -1}));
    EXPECT_FALSE(dvp::isMotorCommandValid({}, {300, -120}));
}

TEST(MotorStateTest, DefaultsToUnavailableFeedback) {
    const dvp::MotorState state;
    EXPECT_FALSE(state.measured_rpm.has_value());
}

TEST(MotorStateTest, DistinguishesMeasuredZeroFromUnavailableFeedback) {
    const dvp::MotorState state{0};
    ASSERT_TRUE(state.measured_rpm.has_value());
    EXPECT_EQ(*state.measured_rpm, 0);
}

TEST(MotorStateTest, PreservesFeedbackOutsideTheCommandRange) {
    const dvp::MotorState state{-121};
    ASSERT_TRUE(state.measured_rpm.has_value());
    EXPECT_EQ(*state.measured_rpm, -121);
    EXPECT_FALSE(dvp::isMotorCommandValid({*state.measured_rpm}, asymmetric_limits));
}
