#pragma once
#include "HTTP/HTTPContext.hpp"
#include <functional>
namespace MNetCore
{
using Next = std::function<void(void)>;
class IMiddleware
{

  public:
    virtual ~IMiddleware() = default;
    virtual void Invoke(HTTPContext &context, Next next) = 0;
};
} // namespace MNetCore
