#include "Host/HostApplicationLifetime.hpp"

namespace MNetCore
{
void HostApplicationLifetime::RegisterApplicationStartedCallback(std::function<void()> callback)
{
    mStartedCallbacks.push_back(callback);
}
void HostApplicationLifetime::RegisterApplicationStoppingCallback(std::function<void()> callback)
{
    mStoppingCallbacks.push_back(callback);
}
void HostApplicationLifetime::RegisterApplicationStoppedCallback(std::function<void()> callback)
{
    mStoppedCallbacks.push_back(callback);
}
void HostApplicationLifetime::StopApplication()
{
    for (auto &&callback : mStoppingCallbacks)
    {
        callback();
    }
    for (auto &&callback : mStoppedCallbacks)
    {
        callback();
    }
}
void HostApplicationLifetime::NotifyStarted()
{
    for (auto &&callback : mStartedCallbacks)
    {
        callback();
    }
}
void HostApplicationLifetime::NotifyStopped()
{
    for (auto &&callback : mStoppingCallbacks)
    {
        callback();
    }
    for (auto &&callback : mStoppedCallbacks)
    {
        callback();
    }
}
} // namespace MNetCore