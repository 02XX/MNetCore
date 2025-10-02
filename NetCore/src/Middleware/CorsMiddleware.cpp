#include "Middleware/CorsMiddleware.hpp"
namespace MNetCore
{
void CorsMiddleware::Invoke(HTTPContext &context, Next next)
{
    if (context.request.GetMethod() == Method::OPTIONS)
    {
        context.response.SetStatus(HTTPSResponseStatus::NoContent);
        context.response.SetHeader("Access-Control-Allow-Origin", "*");
        context.response.SetHeader("Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, OPTIONS");
        context.response.SetHeader("Access-Control-Allow-Headers", "Content-Type, Authorization");
        context.response.SetHeader("Access-Control-Max-Age", "3600");
        return;
    }
    next();
    context.response.SetHeader("Access-Control-Allow-Origin", "*");
    context.response.SetHeader("Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, OPTIONS");
    context.response.SetHeader("Access-Control-Allow-Headers", "Content-Type, Authorization");
}
} // namespace MNetCore