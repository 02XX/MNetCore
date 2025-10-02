#include "Middleware/BodyParserMiddleware.hpp"
#include <stdexcept>
namespace MNetCore
{
void BodyParserMiddleware::Invoke(HTTPContext &context, Next next)
{
    // 解析请求体
    if (context.request.GetHeaders().contains("content-type"))
    {
        const std::string &contentType = context.request.GetHeaders().at("content-type");
        if (contentType == "application/json")
        {
        }
        else if (contentType == "application/x-www-form-urlencoded")
        {
        }
    }
    next();
    context.response.SetBody("Hello from BodyParserMiddleware");
}
} // namespace MNetCore