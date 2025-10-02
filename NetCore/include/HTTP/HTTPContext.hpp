#pragma once

#include "HTTP/HTTPRequest.hpp"
#include "HTTP/HTTPResponse.hpp"

class HTTPContext
{
  public:
    HTTPRequest request{};
    HTTPResponse response{};
};