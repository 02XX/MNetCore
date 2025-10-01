#pragma once
#include "Service/IServiceProvider.hpp"
namespace MNetCore
{
class ServiceProvider final : public Abstract::IServiceProvider
{
  public:
    ~ServiceProvider() override = default;
};
} // namespace MNetCore