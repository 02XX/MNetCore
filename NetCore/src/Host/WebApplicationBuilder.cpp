
#include "Host/WebApplicationBuilder.hpp"
#include "Host/HostApplicationBuilder.hpp"
#include "Host/WebApplication.hpp"
#include "Service/GenericWebHostService.hpp"
#include <memory>

namespace MNetCore
{
std::shared_ptr<WebApplication> WebApplicationBuilder::Build()
{
    mHostBuilder->GetServices()->AddHostedService<GenericWebHostService>();
    mHostBuilder->GetServices()->AddSingleton<MiddlewarePipeline>();
    auto host = mHostBuilder->Build();
    auto pipeline = host->GetServiceProvider()->GetService<MiddlewarePipeline>();
    return std::make_shared<WebApplication>(host, pipeline);
}
} // namespace MNetCore