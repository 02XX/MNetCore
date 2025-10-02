#include "Host/WebApplication.hpp"
#include "Middleware/EndpointMiddleware.hpp"
#include "Middleware/EndpointRoutingMiddleware.hpp"
#include <gtest/gtest.h>
#include <memory>
using namespace MNetCore;

int main()
{
    std::shared_ptr<WebApplicationBuilder> builder;
    builder = WebApplication::CreateBuilder();
    auto app = builder->Build();
    auto endpointSource = app->GetServiceProvider()->GetService<EndpointSource>();
    endpointSource->AddEndpoint(std::make_shared<Endpoint>("/users/{id:int}", Method::GET, [](HTTPContext &context) {
        std::string userId = context.Request.GetParam("id");
        context.Response.SetStatus(HTTPSResponseStatus::OK);
        context.Response.SetHeader("Content-Type", "application/json");
        context.Response.SetBody("{\"id\": " + userId + ", \"name\": \"User" + userId + "\"}");
    }));
    app->Use<EndpointRoutingMiddleware>();
    app->Use<EndpointMiddleware>();
    app->Run();
}