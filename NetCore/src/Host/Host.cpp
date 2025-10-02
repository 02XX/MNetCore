#include "Host/Host.hpp"
#include "Host/HostApplicationBuilder.hpp"
#include "Service/BackgroundService.hpp"
#include <algorithm>
#include <future>
#include <memory>
#include <ranges>
#include <vector>

namespace MNetCore
{
void Host::Start()
{
    mLogger->LogInformation("Host starting...");
    mHostLifetime->WaitForStart();
    mHostStarting = true;
    mHostServices = mServiceProvider->GetHostedServices();
    for (auto &&hostedService : mHostServices)
    {
        if (std::dynamic_pointer_cast<IHostedLifecycleService>(hostedService))
            mLifecycleServices.push_back(std::dynamic_pointer_cast<IHostedLifecycleService>(hostedService));
    }
    std::vector<std::future<void>> futures;
    for (auto &&lifecycleService : mLifecycleServices)
    {
        futures.push_back(std::async(std::launch::async, [lifecycleService]() { lifecycleService->Starting(); }));
    }
    for (auto &&fut : futures)
    {
        fut.wait();
    }
    futures.clear();
    for (auto &&hostedService : mHostServices)
    {
        if (std::dynamic_pointer_cast<BackgroundService>(hostedService))
        {
            hostedService->Start();
        }
        else
        {
            futures.push_back(std::async(std::launch::async, [hostedService]() { hostedService->Start(); }));
        }
    }
    for (auto &&fut : futures)
    {
        fut.wait();
    }
    futures.clear();
    for (auto &&lifecycleService : mLifecycleServices)
    {
        futures.push_back(std::async(std::launch::async, [lifecycleService]() { lifecycleService->Started(); }));
    }
    for (auto &&fut : futures)
    {
        fut.wait();
    }
    futures.clear();
    mHostApplicationLifetime->NotifyStarted();
    mHostStarted = true;
    mHostStarting = false;
    mLogger->LogInformation("Host started.");
}
void Host::Stop()
{
    if (mHostStarting)
        return;
    mHostLifetime->Stop();
    mLogger->LogInformation("Host stopping...");
    auto reversedLifecycle = mLifecycleServices;
    std::ranges::reverse(reversedLifecycle);
    auto reversedServices = mHostServices;
    std::ranges::reverse(reversedServices);
    std::vector<std::future<void>> futures;
    for (auto &&lifecycleService : reversedLifecycle)
    {
        futures.push_back(std::async(std::launch::async, [lifecycleService]() { lifecycleService->Stopping(); }));
    }
    for (auto &&fut : futures)
    {
        fut.wait();
    }
    futures.clear();
    for (auto &&hostedService : reversedServices)
    {
        if (std::dynamic_pointer_cast<BackgroundService>(hostedService))
        {
            hostedService->Stop();
        }
        else
        {
            futures.push_back(std::async(std::launch::async, [hostedService]() { hostedService->Stop(); }));
        }
    }
    for (auto &&fut : futures)
    {
        fut.wait();
    }
    futures.clear();
    for (auto &&lifecycleService : reversedLifecycle)
    {
        futures.push_back(std::async(std::launch::async, [lifecycleService]() { lifecycleService->Stopped(); }));
    }
    for (auto &&fut : futures)
    {
        fut.wait();
    }
    futures.clear();
    mHostApplicationLifetime->NotifyStopped();
    mHostStarted = false;
    mHostStarting = false;
    mLogger->LogInformation("Host stopped.");
}
std::shared_ptr<HostApplicationBuilder> Host::CreateApplicationBuilder()
{
    return std::make_shared<HostApplicationBuilder>();
}
} // namespace MNetCore