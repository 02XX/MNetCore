#include "Host/Host.hpp"
#include <gtest/gtest.h>
#include <memory>
using namespace MNetCore;
TEST(HostTest, CreateApplicationBuilder)
{
    auto builder = MNetCore::Host::CreateApplicationBuilder();
    auto app = builder->Build();
    EXPECT_NE(app, nullptr);
    app->Start();
    app->Stop();
}
