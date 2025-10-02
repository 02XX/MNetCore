#pragma once
#include "Host/IHost.hpp"
#include "Service/IServiceCollection.hpp"
#include <memory>
namespace MNetCore::Abstract
{
class IHostApplicationBuilder
{
  public:
    virtual ~IHostApplicationBuilder() = default;
    virtual std::shared_ptr<IServiceCollection> GetServices() = 0;
};
} // namespace MNetCore::Abstract