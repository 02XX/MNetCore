#pragma once
#include "HTTP/EndPoint.hpp"
#include <memory>
namespace MNetCore
{
class EndpointSource final
{
  private:
    std::vector<std::shared_ptr<Endpoint>> mEndpoints{};

  public:
    ~EndpointSource() = default;
    const std::vector<std::shared_ptr<Endpoint>> &GetEndpoints() const
    {
        return mEndpoints;
    }
    void AddEndpoint(const std::shared_ptr<Endpoint> &endpoint)
    {
        mEndpoints.push_back(endpoint);
    }
};
} // namespace MNetCore