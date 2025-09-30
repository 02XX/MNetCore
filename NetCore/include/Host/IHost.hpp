#pragma once
#include <memory>
class IServiceProvider;
namespace MNetCore::Host
{
class IHost
{
  public:
    virtual ~IHost() = default;
    virtual void Start() = 0;
    virtual void Stop() = 0;
    virtual std::shared_ptr<IServiceProvider> GetServiceProvider() const = 0;
};
} // namespace MNetCore::Host
