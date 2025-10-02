#include "Service/ServiceProvider.hpp"
#include "Service/ServiceCollection.hpp"
#include <vector>
namespace MNetCore
{

std::shared_ptr<IServiceProvider> ServiceProvider::CreateScope()
{
    auto scopedProvider = std::make_shared<ServiceProvider>(mServiceCollection);
    Hypodermic::ContainerBuilder builder;
    for (auto &&factory : mServiceCollection->mSingletonFactories)
    {
        factory(*mContainer, builder);
    }
    scopedProvider->mContainer = builder.buildNestedContainerFrom(*scopedProvider->mContainer);
    scopedProvider->mIsRoot = false;
    return scopedProvider;
}
std::vector<std::shared_ptr<IHostedService>> ServiceProvider::GetHostedServices()
{
    std::vector<std::shared_ptr<IHostedService>> hostedServices;
    for (auto &&factory : mServiceCollection->mHostedServiceFactories)
    {
        hostedServices.push_back(factory(*mContainer));
    }
    return hostedServices;
}
} // namespace MNetCore