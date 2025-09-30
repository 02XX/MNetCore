#pragma once
#include "Host/IHostedService.hpp"
namespace MNetCore::Host
{
class IHostedLifecycleService : public virtual IHostedService
{
  public:
    ~IHostedLifecycleService() override = default;
    virtual void Strarting() = 0;
    virtual void Started() = 0;
    virtual void Stopping() = 0;
    virtual void Stopped() = 0;
};
} // namespace MNetCore::Host
