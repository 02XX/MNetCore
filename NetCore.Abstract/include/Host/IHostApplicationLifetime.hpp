#pragma once
#include <functional>
namespace MNetCore::Abstract
{
class IHostApplicationLifetime
{
  public:
    virtual ~IHostApplicationLifetime() = default;
    virtual void RegisterApplicationStartedCallback(std::function<void()> callback) = 0;
    virtual void RegisterApplicationStoppingCallback(std::function<void()> callback) = 0;
    virtual void RegisterApplicationStoppedCallback(std::function<void()> callback) = 0;
    virtual void StopApplication() = 0;
    virtual void NotifyStarted() = 0;
    virtual void NotifyStopped() = 0;
};
} // namespace MNetCore::Abstract
