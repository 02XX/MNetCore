#pragma once
namespace MNetCore::Host
{
class IHostedService
{
  public:
    virtual ~IHostedService() = default;
    virtual void Strat() = 0;
    virtual void Stop() = 0;
};
} // namespace MNetCore::Host
