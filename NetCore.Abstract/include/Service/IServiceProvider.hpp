#pragma once
#include "Host/IHostedService.hpp"
#include "Service/IServiceCollection.hpp"
#include <memory>
#include <vector>

namespace MNetCore::Abstract
{
class IServiceProvider
{
  protected:
    std::shared_ptr<Hypodermic::Container> mContainer{};
    std::shared_ptr<IServiceCollection> mServiceCollection{};
    std::vector<std::shared_ptr<IHostedService>> mHostedServices{};
    bool mIsRoot{true};
    IServiceProvider() = default;

  public:
    IServiceProvider(std::shared_ptr<IServiceCollection> serviceCollection) : mServiceCollection(serviceCollection)
    {
        mContainer = mServiceCollection->mContainerBuilder.build();
    }
    virtual ~IServiceProvider() = default;

    template <class TInterface> std::shared_ptr<TInterface> GetService()
    {
        return mContainer->resolve<TInterface>();
    }
    virtual std::shared_ptr<IServiceProvider> CreateScope() = 0;
    virtual std::vector<std::shared_ptr<IHostedService>> GetHostedServices() = 0;
};
} // namespace MNetCore::Abstract
