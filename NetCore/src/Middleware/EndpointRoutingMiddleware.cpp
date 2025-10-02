#include "Middleware/EndpointRoutingMiddleware.hpp"
#include "HTTP/EndPoint.hpp"
#include <sstream>
namespace MNetCore
{
EndpointRoutingMiddleware::EndpointRoutingMiddleware(std::shared_ptr<EndpointSource> endpointSource)
    : mEndpointSource(std::move(endpointSource))
{
    mRoot = std::make_unique<TrieNode>();
    // 构建Trie树
    auto current = mRoot.get();
    for (const auto &endpoint : mEndpointSource->GetEndpoints())
    {
        auto segments = SplitPath(endpoint->GetPath());
        for (const auto &segment : segments)
        {
            if (IsDynamicSegment(segment))
            {
                auto [paramName, paramType] = ParseDynamicSegment(segment);
                if (!current->DynamicChild)
                {
                    current->DynamicChild = std::make_unique<TrieNode>();
                    current->DynamicChild->ParamName = paramName;
                    current->DynamicChild->ParamType = paramType;
                }
                current = current->DynamicChild.get();
            }
            else
            {
                if (current->Children.find(segment) == current->Children.end())
                {
                    current->Children[segment] = std::make_unique<TrieNode>();
                }
                current = current->Children[segment].get();
            }
        }
        current->Endpoint = endpoint;
    }
}
void EndpointRoutingMiddleware::Invoke(HTTPContext &context, Next next)
{
    // 路由处理逻辑
    auto current = mRoot.get();
    auto segments = SplitPath(context.Request.GetUrl());
    for (const auto &segment : segments)
    {
        // 优先匹配静态路径
        if (current->Children.contains(segment))
        {
            current = current->Children[segment].get();
        }
        else if (current->DynamicChild)
        {
            // 是否是整数
            if (current->DynamicChild->ParamType == "int")
            {
                try
                {
                    std::stoi(segment);
                    current = current->DynamicChild.get();
                    context.Request.SetParam(current->ParamName, segment);
                }
                catch (const std::exception &)
                {
                    // 不是整数，路由匹配失败
                    context.Response.SetStatus(HTTPSResponseStatus::NotFound);
                    context.Response.SetBody("404 Not Found");
                    return;
                }
            }
            else if (current->DynamicChild->ParamType == "string")
            {
                // 字符串类型，直接接受
                current = current->DynamicChild.get();
                context.Request.SetParam(current->ParamName, segment);
            }
            else
            {
                // 未知类型，路由匹配失败
                context.Response.SetStatus(HTTPSResponseStatus::NotFound);
                context.Response.SetBody("404 Not Found");
                return;
            }
        }
        else
        {
            // 未找到匹配的路由
            context.Response.SetStatus(HTTPSResponseStatus::NotFound);
            context.Response.SetBody("404 Not Found");
            return;
        }
    }
    if (current->Endpoint && current->Endpoint->GetMethod() == context.Request.GetMethod())
    {
        context.Endpoint = current->Endpoint;
    }
    else
    {
        // 未找到匹配的路由
        context.Response.SetStatus(HTTPSResponseStatus::NotFound);
        context.Response.SetBody("404 Not Found");
        return;
    }
    next();
}
std::vector<std::string> EndpointRoutingMiddleware::SplitPath(const std::string &path) const
{
    std::vector<std::string> segments;
    std::istringstream stream(path);
    std::string segment;
    while (std::getline(stream, segment, '/'))
    {
        if (!segment.empty())
        {
            segments.push_back(segment);
        }
    }
    return segments;
}
bool EndpointRoutingMiddleware::IsDynamicSegment(const std::string &segment) const
{
    return !segment.empty() && segment.front() == '{' && segment.back() == '}';
}
std::pair<std::string, std::string> EndpointRoutingMiddleware::ParseDynamicSegment(const std::string &segment) const
{
    if (!IsDynamicSegment(segment))
    {
        throw std::invalid_argument("Invalid dynamic segment");
    }
    // Remove the curly braces
    std::string inner = segment.substr(1, segment.size() - 2);
    std::string name;
    std::string type = "string";
    auto colonPos = inner.find(':');
    if (colonPos != std::string::npos)
    {
        name = inner.substr(0, colonPos);
        type = inner.substr(colonPos + 1);
    }
    else
    {
        name = inner;
    }
    return {name, type};
}
} // namespace MNetCore