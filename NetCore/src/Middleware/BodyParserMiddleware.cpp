#include "Middleware/BodyParserMiddleware.hpp"
#include <stdexcept>
namespace MNetCore
{
void BodyParserMiddleware::Invoke(HTTPContext &context, Next next)
{
    // 解析请求体
    if (context.Request.GetHeaders().contains("content-type"))
    {
        const std::string &contentType = context.Request.GetHeaders().at("content-type");
        if (contentType == "application/json")
        {
        }
        else if (contentType == "application/x-www-form-urlencoded")
        {
        }
    }
    next();
    context.Response.SetBody("Hello from BodyParserMiddleware");
}
} // namespace MNetCore