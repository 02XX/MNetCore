#pragma once
#include "Service/IServiceCollection.hpp"
#include <memory>

namespace MNetCore::Abstract
{
class IServiceProvider
{
  protected:
    std::shared_ptr<Hypodermic::Container> mContainer;
    std::shared_ptr<IServiceCollection> mServiceCollection;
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
};
} // namespace MNetCore::Abstract
