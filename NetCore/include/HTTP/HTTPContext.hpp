#pragma once
#include "HTTP/HTTPRequest.hpp"
#include "HTTP/HTTPResponse.hpp"
#include <memory>
namespace MNetCore
{
class Endpoint;
class HTTPContext
{
  public:
    HTTPRequest Request{};
    HTTPResponse Response{};
    std::shared_ptr<Endpoint> Endpoint{nullptr};
};
} // namespace MNetCore
