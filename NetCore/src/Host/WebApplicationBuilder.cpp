
#include "Host/WebApplicationBuilder.hpp"
#include "Host/HostApplicationBuilder.hpp"
#include "Host/WebApplication.hpp"
#include "Middleware/BodyParserMiddleware.hpp"
#include "Middleware/CorsMiddleware.hpp"
#include "Middleware/EndpointMiddleware.hpp"
#include "Middleware/EndpointRoutingMiddleware.hpp"
#include "Middleware/ExceptionMiddleware.hpp"
#include "Service/GenericWebHostService.hpp"
#include <memory>

namespace MNetCore
{
std::shared_ptr<WebApplication> WebApplicationBuilder::Build()
{
    mHostBuilder->GetServices()->AddHostedService<GenericWebHostService>();
    mHostBuilder->GetServices()->AddSingleton<MiddlewarePipeline>();
    mHostBuilder->GetServices()->AddSingleton<EndpointSource>();
    mHostBuilder->GetServices()->AddSingleton<ExceptionMiddleware>();
    mHostBuilder->GetServices()->AddSingleton<CorsMiddleware>();
    mHostBuilder->GetServices()->AddSingleton<BodyParserMiddleware>();
    mHostBuilder->GetServices()->AddSingleton<EndpointRoutingMiddleware>();
    mHostBuilder->GetServices()->AddSingleton<EndpointMiddleware>();
    auto host = mHostBuilder->Build();
    auto pipeline = host->GetServiceProvider()->GetService<MiddlewarePipeline>();
    return std::make_shared<WebApplication>(host, pipeline);
}
} // namespace MNetCore