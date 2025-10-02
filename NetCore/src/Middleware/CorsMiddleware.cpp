#include "Middleware/CorsMiddleware.hpp"
namespace MNetCore
{
void CorsMiddleware::Invoke(HTTPContext &context, Next next)
{
    if (context.Request.GetMethod() == Method::OPTIONS)
    {
        context.Response.SetStatus(HTTPSResponseStatus::NoContent);
        context.Response.SetHeader("Access-Control-Allow-Origin", "*");
        context.Response.SetHeader("Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, OPTIONS");
        context.Response.SetHeader("Access-Control-Allow-Headers", "Content-Type, Authorization");
        context.Response.SetHeader("Access-Control-Max-Age", "3600");
        return;
    }
    next();
    context.Response.SetHeader("Access-Control-Allow-Origin", "*");
    context.Response.SetHeader("Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, OPTIONS");
    context.Response.SetHeader("Access-Control-Allow-Headers", "Content-Type, Authorization");
}
} // namespace MNetCore