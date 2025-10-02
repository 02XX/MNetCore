#pragma once
#include "Middleware/IMiddleware.hpp"
namespace MNetCore
{
class CorsMiddleware : public virtual IMiddleware
{
  public:
    void Invoke(HTTPContext &context, Next next) override;
};
} // namespace MNetCore