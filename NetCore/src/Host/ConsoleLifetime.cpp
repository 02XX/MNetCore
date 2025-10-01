
#include "Host/ConsoleLifetime.hpp"
#include <csignal>
namespace MNetCore
{
std::vector<ConsoleLifetime *> ConsoleLifetime::sInstances{};
ConsoleLifetime::ConsoleLifetime(std::shared_ptr<ILogger> logger) : mLogger(logger)
{
    sInstances.push_back(this);
    std::signal(SIGINT, OnSignal);
    std::signal(SIGTERM, OnSignal);
}
void ConsoleLifetime::WaitForStart()
{
    mLogger->LogInformation("Press Ctrl+C to exit.");
}
void ConsoleLifetime::Stop()
{
    mStopPromise.get_future().get();
    mLogger->LogInformation("Exited.");
}
void ConsoleLifetime::OnSignal(int signal)
{
    for (auto instance : sInstances)
    {
        instance->mStopPromise.set_value();
    }
}
} // namespace MNetCore