#pragma once

#include <string>
#include <unordered_map>
namespace MNetCore
{
enum class HTTPSResponseStatus
{
    OK = 200,
    Created = 201,
    Accepted = 202,
    NoContent = 204,
    MovePermanently = 301,
    BadRequest = 400,
    Unauthorized = 401,
    Forbidden = 403,
    NotFound = 404,
    Conflict = 409,
    InternalServerError = 500
};

class HTTPResponse
{
  private:
    // 响应行
    int HttpMajor{1};
    int HttpMinor{1};
    HTTPSResponseStatus Status{HTTPSResponseStatus::OK};
    std::string StatusMessage{"OK"};
    // 响应头
    std::unordered_map<std::string, std::string> Headers;
    // 响应体
    std::string Body;

  public:
    void Reset()
    {
        HttpMajor = 1;
        HttpMinor = 1;
        Status = HTTPSResponseStatus::OK;
        StatusMessage = "OK";
        Headers.clear();
        Body.clear();
    }
    void SetVersion(int major, int minor)
    {
        HttpMajor = major;
        HttpMinor = minor;
    }
    void SetStatus(HTTPSResponseStatus status)
    {
        Status = status;
        switch (status)
        {
        case HTTPSResponseStatus::OK:
            StatusMessage = "OK";
            break;
        case HTTPSResponseStatus::Created:
            StatusMessage = "Created";
            break;
        case HTTPSResponseStatus::Accepted:
            StatusMessage = "Accepted";
            break;
        case HTTPSResponseStatus::NoContent:
            StatusMessage = "No Content";
            break;
        case HTTPSResponseStatus::MovePermanently:
            StatusMessage = "Moved Permanently";
            break;
        case HTTPSResponseStatus::BadRequest:
            StatusMessage = "Bad Request";
            break;
        case HTTPSResponseStatus::Unauthorized:
            StatusMessage = "Unauthorized";
            break;
        case HTTPSResponseStatus::Forbidden:
            StatusMessage = "Forbidden";
            break;
        case HTTPSResponseStatus::NotFound:
            StatusMessage = "Not Found";
            break;
        case HTTPSResponseStatus::Conflict:
            StatusMessage = "Conflict";
            break;
        case HTTPSResponseStatus::InternalServerError:
            StatusMessage = "Internal Server Error";
            break;
        }
    }
    void SetHeader(const std::string &key, const std::string &value)
    {
        Headers[key] = value;
    }
    void SetBody(const std::string &body)
    {
        Body = body;
        SetHeader("Content-Length", std::to_string(Body.size()));
    }
    std::string ToString() const
    {
        std::string response;
        response += "HTTP/" + std::to_string(HttpMajor) + "." + std::to_string(HttpMinor) + " " +
                    std::to_string(static_cast<int>(Status)) + " " + StatusMessage + "\r\n";
        for (const auto &[key, value] : Headers)
        {
            response += key + ": " + value + "\r\n";
        }
        response += "\r\n";
        response += Body;
        return response;
    }
};
} // namespace MNetCore