#pragma once
#include "Host/HostApplicationBuilder.hpp"
#include "Host/IHost.hpp"
#include "Host/IHostApplicationLifetime.hpp"
#include "Host/IHostLifetime.hpp"
#include "Host/IHostedLifecycleService.hpp"
#include "Host/IHostedService.hpp"
#include "Service/ILogger.hpp"
#include <memory>
#include <vector>


using namespace MNetCore::Abstract;
namespace MNetCore
{
class Host : public virtual IHost
{
  private:
    // DI
    std::shared_ptr<ILogger> mLogger{};
    std::shared_ptr<IServiceProvider> mServiceProvider{};
    std::shared_ptr<IHostApplicationLifetime> mHostApplicationLifetime{};
    std::shared_ptr<IHostLifetime> mHostLifetime{};
    // TODO:
    // IHostEnvironment
    // IOptions
    // PhysicalFileProvider

  private:
    std::vector<std::shared_ptr<IHostedService>> mHostServices{};
    std::vector<std::shared_ptr<IHostedLifecycleService>> mLifecycleServices{};
    bool mHostStarting{false};
    bool mHostStarted{false};

  public:
    Host(std::shared_ptr<IServiceProvider> serviceProvider, std::shared_ptr<ILogger> logger,
         std::shared_ptr<IHostApplicationLifetime> hostApplicationLifetime, std::shared_ptr<IHostLifetime> hostLifetime)
        : mServiceProvider(serviceProvider), mLogger(logger), mHostApplicationLifetime(hostApplicationLifetime),
          mHostLifetime(hostLifetime)
    {
    }
    ~Host() override = default;
    void Start() override;
    void Stop() override;
    std::shared_ptr<IServiceProvider> GetServiceProvider() const override
    {
        return mServiceProvider;
    }
    static std::shared_ptr<HostApplicationBuilder> CreateApplicationBuilder();
};
} // namespace MNetCore