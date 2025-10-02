#pragma once
#include "HTTP/HTTPContext.hpp"
#include <functional>
#include <string>
namespace MNetCore
{
class Endpoint final
{
  private:
    std::function<void(HTTPContext &)> mHandler;
    Method mMethod{Method::UNKNOWN};
    std::string mPath;

  public:
    ~Endpoint() = default;
    Endpoint(const std::string &path, Method method, std::function<void(HTTPContext &)> handler)
        : mPath(path), mMethod(method), mHandler(handler)
    {
    }
    const std::string &GetPath() const
    {
        return mPath;
    }
    Method GetMethod() const
    {
        return mMethod;
    }
    void Handle(HTTPContext &context) const
    {
        mHandler(context);
    }
};
} // namespace MNetCore