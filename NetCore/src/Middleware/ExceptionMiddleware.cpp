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
        context.Response.SetStatus(HTTPSResponseStatus::InternalServerError);
        context.Response.SetBody(std::string("Internal Server Error: ") + ex.what());
        context.Response.SetHeader("Content-Type", "text/plain");
    }
    catch (...)
    {
        context.Response.SetStatus(HTTPSResponseStatus::InternalServerError);
        context.Response.SetBody("Internal Server Error: Unknown exception");
        context.Response.SetHeader("Content-Type", "text/plain");
    }
}
} // namespace MNetCore