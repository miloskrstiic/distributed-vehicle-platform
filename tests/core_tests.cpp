#include <gtest/gtest.h>
#include <dvp/command_freshness.hpp>
#include <chrono>

using namespace std::chrono_literals;

TEST(CommandFreshnessTest, AcceptsFreshCommand)
{
    EXPECT_TRUE(dvp::isCommandFresh(50ms, 100ms));
}

TEST(CommandFreshnessTest, RejectsExpiredCommand)
{
    EXPECT_FALSE(dvp::isCommandFresh(101ms, 100ms));
}

TEST(CommandFreshnessTest, RejectsCommandAtTimeout)
{
    EXPECT_FALSE(dvp::isCommandFresh(100ms, 100ms));
}