#include "Host/HostApplicationBuilder.hpp"
#include "Host/ConsoleLifetime.hpp"
#include "Host/Host.hpp"
#include "Host/HostApplicationLifetime.hpp"
#include "Service/ConsoleLogger.hpp"
#include "Service/ServiceProvider.hpp"
#include <memory>
namespace MNetCore
{
std::shared_ptr<IHost> HostApplicationBuilder::Build()
{
    InitializeServiceProvider();
    mServiceProvider = std::make_shared<ServiceProvider>(mService);
    return std::make_shared<Host>(mServiceProvider, mServiceProvider->GetService<ILogger>(),
                                  mServiceProvider->GetService<IHostApplicationLifetime>(),
                                  mServiceProvider->GetService<IHostLifetime>());
}
void HostApplicationBuilder::InitializeServiceProvider()
{
    mService->AddSingleton<ILogger, ConsoleLogger>();
    mService->AddSingleton<IHostApplicationLifetime, HostApplicationLifetime>();
    mService->AddSingleton<IHostLifetime, ConsoleLifetime>();
}
} // namespace MNetCore