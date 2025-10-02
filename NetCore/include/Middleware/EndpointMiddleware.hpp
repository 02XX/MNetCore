#pragma once
#include "HTTP/EndPoint.hpp"
#include "HTTP/EndpointSource.hpp"
#include "Host/WebApplication.hpp"
#include "Middleware/IMiddleware.hpp"
#include <memory>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>
namespace MNetCore
{
class EndpointMiddleware : public virtual IMiddleware
{
  private:
    // DI
    std::shared_ptr<EndpointSource> mEndpointSource{};

  public:
    EndpointMiddleware(std::shared_ptr<EndpointSource> endpointSource);
    void Invoke(HTTPContext &context, Next next) override;
};
} // namespace MNetCore
