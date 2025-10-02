#include "Host/WebApplication.hpp"
#include <gtest/gtest.h>
#include <memory>
using namespace MNetCore;
class WebApplicationTest : public ::testing::Test
{
  private:
  protected:
    std::shared_ptr<WebApplicationBuilder> builder;
    void SetUp() override
    {
        builder = WebApplication::CreateBuilder();
    }
    void TearDown() override
    {
    }
};
TEST_F(WebApplicationTest, CreateAPP)
{
    auto app = builder->Build();
    EXPECT_NE(app, nullptr);
    app->Start();
    app->Stop();
}
