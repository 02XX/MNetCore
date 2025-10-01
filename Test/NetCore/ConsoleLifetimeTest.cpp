#include "Host/ConsoleLifetime.hpp"
#include "Service/ConsoleLogger.hpp"
#include <gtest/gtest.h>
#include <memory>
using namespace MNetCore;
TEST(ConsoleLifetimeTest, Wait_Signal)
{
    auto logger = std::make_shared<ConsoleLogger>();
    auto lifetime = std::make_shared<ConsoleLifetime>(logger);
    lifetime->WaitForStart();
    lifetime->Stop();
}