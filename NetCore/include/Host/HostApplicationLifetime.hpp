#pragma once
#include "Host/IHostApplicationLifetime.hpp"
using namespace MNetCore::Abstract;
namespace MNetCore
{
class HostApplicationLifetime final : public virtual IHostApplicationLifetime
{
  public:
    ~HostApplicationLifetime() override = default;
    void RegisterApplicationStartedCallback(std::function<void()> callback) override;
    void RegisterApplicationStoppingCallback(std::function<void()> callback) override;
    void RegisterApplicationStoppedCallback(std::function<void()> callback) override;
    void StopApplication() override;
    void NotifyStarted() override;
    void NotifyStopped() override;

  private:
    std::vector<std::function<void()>> mStartedCallbacks{};
    std::vector<std::function<void()>> mStoppingCallbacks{};
    std::vector<std::function<void()>> mStoppedCallbacks{};
};
} // namespace MNetCore