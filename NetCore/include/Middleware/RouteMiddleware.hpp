#pragma once
#include "Middleware/IMiddleware.hpp"
#include <unordered_map>
#include <utility>
namespace MNetCore
{
class RouteMiddleware : public virtual IMiddleware
{
  private:
  public:
    void Invoke(HTTPContext &context, Next next) override;
    void AddRoute(Method method, const std::string &path, std::function<void(HTTPRequest &, HTTPResponse &)> handler)
    {
    }
    void RemoveRoute(Method method, const std::string &path)
    {
    }
    void MapGet(const std::string &path, std::function<void(HTTPRequest &, HTTPResponse &)> handler)
    {
        AddRoute(Method::GET, path, handler);
    }
    void MapPost(const std::string &path, std::function<void(HTTPRequest &, HTTPResponse &)> handler)
    {
        AddRoute(Method::POST, path, handler);
    }
    void MapPut(const std::string &path, std::function<void(HTTPRequest &, HTTPResponse &)> handler)
    {
        AddRoute(Method::PUT, path, handler);
    }
    void MapDelete(const std::string &path, std::function<void(HTTPRequest &, HTTPResponse &)> handler)
    {
        AddRoute(Method::DELETE, path, handler);
    }
    void MapPatch(const std::string &path, std::function<void(HTTPRequest &, HTTPResponse &)> handler)
    {
        AddRoute(Method::PATCH, path, handler);
    }
    void MapOptions(const std::string &path, std::function<void(HTTPRequest &, HTTPResponse &)> handler)
    {
        AddRoute(Method::OPTIONS, path, handler);
    }
};

} // namespace MNetCore
