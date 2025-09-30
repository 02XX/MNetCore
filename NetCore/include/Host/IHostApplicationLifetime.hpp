#pragma once
#include <functional>
namespace MNetCore::Host
{
class IHostApplicationLifetime
{
  public:
    virtual ~IHostApplicationLifetime() = default;
    virtual void RegisterApplicationStartedCallback(std::function<void()> callback) = 0;
    virtual void RegisterApplicationStoppingCallback(std::function<void()> callback) = 0;
    virtual void RegisterApplicationStoppedCallback(std::function<void()> callback) = 0;
    virtual void StopApplication() = 0;
};
} // namespace MNetCore::Host
