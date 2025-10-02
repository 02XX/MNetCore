#include "Middleware/ExceptionMiddleware.hpp"
#include "HTTP/HTTPResponse.hpp"
namespace MNetCore
{
void ExceptionMiddleware::Invoke(HTTPContext &context, Next next)
{
    try
    {
        next();
    }
    catch (const std::exception &ex)
    {
        context.response.SetStatus(HTTPSResponseStatus::InternalServerError);
        context.response.SetBody(std::string("Internal Server Error: ") + ex.what());
        context.response.SetHeader("Content-Type", "text/plain");
    }
    catch (...)
    {
        context.response.SetStatus(HTTPSResponseStatus::InternalServerError);
        context.response.SetBody("Internal Server Error: Unknown exception");
        context.response.SetHeader("Content-Type", "text/plain");
    }
}
} // namespace MNetCore