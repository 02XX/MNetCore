#include "HTTP/HTTPRequest.hpp"
#include <cstring>
namespace MNetCore
{

http_parser_settings HTTPRequest::Settings{
    // 解析请求行
    .on_message_begin = [](http_parser *parser) -> int {
        auto *request = static_cast<HTTPRequest *>(parser->data);
        request->State = ParseState::RequestLine;
        request->Reset();
        return 0;
    },
    .on_url = [](http_parser *parser, const char *at, size_t length) -> int {
        auto *request = static_cast<HTTPRequest *>(parser->data);
        request->State = ParseState::RequestLine;
        request->Url.append(at, length);
        return 0;
    },
    // 解析请求头
    .on_header_field = [](http_parser *parser, const char *at, size_t length) -> int {
        auto *request = static_cast<HTTPRequest *>(parser->data);
        request->State = ParseState::Headers;
        if (!request->CurrentHeaderValue.empty())
        {
            request->Headers[request->CurrentHeaderField] = request->CurrentHeaderValue;
            request->CurrentHeaderField.clear();
            request->CurrentHeaderValue.clear();
        }
        request->CurrentHeaderField.append(at, length);
        return 0;
    },
    .on_header_value = [](http_parser *parser, const char *at, size_t length) -> int {
        auto *request = static_cast<HTTPRequest *>(parser->data);
        request->State = ParseState::Headers;
        request->CurrentHeaderValue.append(at, length);
        return 0;
    },
    .on_headers_complete = [](http_parser *parser) -> int {
        auto *request = static_cast<HTTPRequest *>(parser->data);
        request->State = ParseState::Headers;
        if (!request->CurrentHeaderField.empty())
        {
            request->Headers[request->CurrentHeaderField] = request->CurrentHeaderValue;
            request->CurrentHeaderField.clear();
            request->CurrentHeaderValue.clear();
        }
        auto method = http_method_str(static_cast<http_method>(parser->method));
        if (strcmp(method, "GET") == 0)
            request->Method = Method::GET;
        else if (strcmp(method, "POST") == 0)
            request->Method = Method::POST;
        else if (strcmp(method, "PUT") == 0)
            request->Method = Method::PUT;
        else if (strcmp(method, "DELETE") == 0)
            request->Method = Method::DELETE;
        else if (strcmp(method, "HEAD") == 0)
            request->Method = Method::HEAD;
        else if (strcmp(method, "OPTIONS") == 0)
            request->Method = Method::OPTIONS;
        else if (strcmp(method, "PATCH") == 0)
            request->Method = Method::PATCH;
        else
            request->Method = Method::UNKNOWN;
        request->HttpMajor = parser->http_major;
        request->HttpMinor = parser->http_minor;
        return 0;
    },
    // 解析请求体
    .on_body = [](http_parser *parser, const char *at, size_t length) -> int {
        auto *request = static_cast<HTTPRequest *>(parser->data);
        request->State = ParseState::Body;
        request->Body.append(at, length);
        return 0;
    },
    .on_message_complete = [](http_parser *parser) -> int {
        auto *request = static_cast<HTTPRequest *>(parser->data);
        request->State = ParseState::Complete;
        return 0;
    }};

HTTPRequest::HTTPRequest()
{
    http_parser_init(&Parser, HTTP_REQUEST);
    Parser.data = this;
}
} // namespace MNetCore