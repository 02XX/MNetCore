#include "Middleware/RouteMiddleware.hpp"
namespace MNetCore
{
void RouteMiddleware::Invoke(HTTPContext &context, Next next)
{
    // 路由处理逻辑

    next();
}
} // namespace MNetCore