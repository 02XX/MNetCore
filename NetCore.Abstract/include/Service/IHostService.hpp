#pragma once
namespace MNetCore::Abstract
{
class IHostedService
{
  public:
    virtual ~IHostedService() = default;
    virtual void Start() = 0;
    virtual void Stop() = 0;
};
} // namespace MNetCore::Abstract
