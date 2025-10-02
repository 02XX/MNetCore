#pragma once
#include "Service/IServiceProvider.hpp"
#include <memory>

using namespace MNetCore::Abstract;
namespace MNetCore
{
class ServiceProvider final : public IServiceProvider
{
  public:
    ServiceProvider(std::shared_ptr<IServiceCollection> serviceCollection) : IServiceProvider(serviceCollection)
    {
    }
    ~ServiceProvider() override = default;
    std::shared_ptr<IServiceProvider> CreateScope() override;
};
} // namespace MNetCore