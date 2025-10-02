#pragma once
#include "Host/HostApplicationBuilder.hpp"
#include <memory>
using namespace MNetCore::Abstract;
namespace MNetCore
{
class WebApplication;
class WebApplicationBuilder final : public virtual IHostApplicationBuilder
{
  private:
    std::unique_ptr<HostApplicationBuilder> mHostBuilder{};

  public:
    WebApplicationBuilder() : mHostBuilder(std::make_unique<HostApplicationBuilder>())
    {
    }
    ~WebApplicationBuilder() override = default;
    std::shared_ptr<IServiceCollection> GetServices() override
    {
        return mHostBuilder->GetServices();
    }
    std::shared_ptr<WebApplication> Build();
};
} // namespace MNetCore