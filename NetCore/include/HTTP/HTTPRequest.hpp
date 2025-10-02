#include <cstddef>
#include <http_parser.h>
#include <string>
#include <unordered_map>
namespace MNetCore
{
enum class Method
{
    GET,
    POST,
    PUT,
    DELETE,
    HEAD,
    OPTIONS,
    PATCH,
    UNKNOWN
};
enum class ParseState
{
    RequestLine,
    Headers,
    Body,
    Complete
};
class HTTPRequest
{
    friend class GenericWebHostService;

  private:
    http_parser Parser;
    static http_parser_settings Settings;
    std::string CurrentHeaderField;
    std::string CurrentHeaderValue;
    ParseState State{ParseState::RequestLine};

  private:
    // 请求行
    Method Method{Method::UNKNOWN};
    std::string Url;
    int HttpMajor;
    int HttpMinor;
    // 请求头
    std::unordered_map<std::string, std::string> Headers;
    // 请求体
    std::string Body;

    // 请求参数
    std::unordered_map<std::string, std::string> Params;

  public:
    HTTPRequest();
    void Reset()
    {
        Method = Method::UNKNOWN;
        State = ParseState::RequestLine;
        Url.clear();
        HttpMajor = 0;
        HttpMinor = 0;
        Headers.clear();
        Body.clear();
        CurrentHeaderField.clear();
        CurrentHeaderValue.clear();
        Parser.data = this;
    }
    size_t Parse(const char *data, size_t len)
    {
        return http_parser_execute(&Parser, &Settings, data, len);
    }
    void SetVersion(int major, int minor)
    {
        HttpMajor = major;
        HttpMinor = minor;
    }
    void SetMethod(enum Method method)
    {
        Method = method;
    }
    void SetUrl(const std::string &url)
    {
        Url = url;
    }
    void SetHeader(const std::string &key, const std::string &value)
    {
        Headers[key] = value;
    }
    void SetBody(const std::string &body)
    {
        Body = body;
    }

    enum Method GetMethod() const
    {
        return Method;
    }
    const std::string &GetUrl() const
    {
        return Url;
    }
    int GetHttpMajor() const
    {
        return HttpMajor;
    }
    int GetHttpMinor() const
    {
        return HttpMinor;
    }
    const std::unordered_map<std::string, std::string> &GetHeaders() const
    {
        return Headers;
    }
    const std::string &GetBody() const
    {
        return Body;
    }
    ParseState GetState() const
    {
        return State;
    }
    void SetParam(const std::string &key, const std::string &value)
    {
        Params[key] = value;
    }
    std::string GetParam(const std::string &key) const
    {
        if (Params.contains(key))
        {
            return Params.at(key);
        }
        return "";
    }
};
} // namespace MNetCore