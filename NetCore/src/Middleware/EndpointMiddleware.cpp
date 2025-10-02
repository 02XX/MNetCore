#include "Middleware/EndpointMiddleware.hpp"

namespace MNetCore
{
EndpointMiddleware::EndpointMiddleware(std::shared_ptr<EndpointSource> endpointSource) : mEndpointSource(endpointSource)
{
}
void EndpointMiddleware::Invoke(HTTPContext &context, Next next)
{
    if (context.Endpoint != nullptr)
    {
        context.Endpoint->Handle(context);
    }
    else
    {
        context.Response.SetStatus(HTTPSResponseStatus::NotFound);
        context.Response.SetBody("404 Not Found");
        context.Response.SetHeader("Content-Type", "text/plain");
    }
}
} // namespace MNetCore