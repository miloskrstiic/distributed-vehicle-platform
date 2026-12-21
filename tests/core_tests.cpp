#include <chrono>
#include <dvp/command_freshness.hpp>
#include <gtest/gtest.h>

using namespace std::chrono_literals;

TEST(CommandFreshnessTest, AcceptsFreshCommand) {
    EXPECT_TRUE(dvp::isCommandFresh(50ms, 100ms));
}

TEST(CommandFreshnessTest, RejectsExpiredCommand) {
    EXPECT_FALSE(dvp::isCommandFresh(101ms, 100ms));
}

TEST(CommandFreshnessTest, RejectsCommandAtTimeout) {
    EXPECT_FALSE(dvp::isCommandFresh(100ms, 100ms));
}

TEST(CommandFreshnessTest, AcceptsCommandAtReceipt) {
    EXPECT_TRUE(dvp::isCommandFresh(0ms, 100ms));
}

TEST(CommandFreshnessTest, AcceptsCommandJustBeforeTimeout) {
    EXPECT_TRUE(dvp::isCommandFresh(99ms, 100ms));
}

TEST(CommandFreshnessTest, RejectsNegativeElapsedTime) {
    EXPECT_FALSE(dvp::isCommandFresh(-1ms, 100ms));
}

TEST(CommandFreshnessTest, RejectsZeroTimeoutAtReceipt) {
    EXPECT_FALSE(dvp::isCommandFresh(0ms, 0ms));
}

TEST(CommandFreshnessTest, RejectsNegativeTimeout) {
    EXPECT_FALSE(dvp::isCommandFresh(10ms, -100ms));
}
