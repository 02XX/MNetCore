#pragma once
#include "Middleware/IMiddleware.hpp"
namespace MNetCore
{
class ExceptionMiddleware : public virtual IMiddleware
{
  public:
    void Invoke(HTTPContext &context, Next next) override;
};
} // namespace MNetCore