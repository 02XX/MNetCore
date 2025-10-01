#pragma once
namespace MNetCore::Abstract
{
class IHostLifetime
{
  public:
    virtual ~IHostLifetime() = default;
    virtual void WaitForStart() = 0;
    virtual void Stop() = 0;
};
} // namespace MNetCore::Abstract
