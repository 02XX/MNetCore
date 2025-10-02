#pragma once
#include "Host/IHost.hpp"
#include "Host/IHostApplicationBuilder.hpp"
#include "Service/IServiceCollection.hpp"
#include "Service/IServiceProvider.hpp"
#include <memory>
using namespace MNetCore::Abstract;
namespace MNetCore
{
class HostApplicationBuilder : public virtual IHostApplicationBuilder
{
  private:
    std::shared_ptr<IServiceCollection> mService;
    std::shared_ptr<IServiceProvider> mServiceProvider;

  private:
    void InitializeServiceProvider();

  public:
    HostApplicationBuilder()
    {
        mService = std::make_shared<IServiceCollection>();
    }
    ~HostApplicationBuilder() override = default;
    std::shared_ptr<IServiceCollection> GetServices() override
    {
        return mService;
    }
    std::shared_ptr<IHost> Build();
};
} // namespace MNetCore