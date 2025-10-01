#pragma once
#include "Host/IHostLifetime.hpp"
#include "Service/ILogger.hpp"
#include <future>
#include <memory>
#include <vector>
using namespace MNetCore::Abstract;
namespace MNetCore
{
class ConsoleLifetime final : public IHostLifetime
{
  private:
    // DI
    std::shared_ptr<ILogger> mLogger;

  private:
    std::promise<void> mStopPromise{};
    static std::vector<ConsoleLifetime *> sInstances;

  public:
    ConsoleLifetime(std::shared_ptr<ILogger> logger);
    ~ConsoleLifetime() override = default;
    void WaitForStart() override;
    void Stop() override;

  private:
    static void OnSignal(int signal);
};
} // namespace MNetCore