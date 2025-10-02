#pragma once
#include "HTTP/EndPoint.hpp"
#include "HTTP/EndpointSource.hpp"
#include "Middleware/IMiddleware.hpp"
#include <memory>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>
namespace MNetCore
{
class TrieNode
{
  public:
    std::unordered_map<std::string, std::unique_ptr<TrieNode>> Children;
    std::shared_ptr<Endpoint> Endpoint{nullptr};
    // 动态
    std::string ParamName;
    std::string ParamType; // int, string
    std::unique_ptr<TrieNode> DynamicChild{nullptr};
    TrieNode() = default;
};
class EndpointRoutingMiddleware : public virtual IMiddleware
{
  private:
    // DI
    std::shared_ptr<EndpointSource> mEndpointSource{};

  private:
    std::unique_ptr<TrieNode> mRoot{};

  public:
    EndpointRoutingMiddleware(std::shared_ptr<EndpointSource> endpointSource);
    void Invoke(HTTPContext &context, Next next) override;

  private:
    std::vector<std::string> SplitPath(const std::string &path) const;
    bool IsDynamicSegment(const std::string &segment) const;
    std::pair<std::string, std::string> ParseDynamicSegment(const std::string &segment) const;
};

} // namespace MNetCore
