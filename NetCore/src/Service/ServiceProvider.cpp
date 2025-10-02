#include "Service/ServiceProvider.hpp"
#include "Service/ServiceCollection.hpp"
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
} // namespace MNetCore