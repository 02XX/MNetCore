#pragma once
#include "Service/IServiceCollection.hpp"
using namespace MNetCore::Abstract;
namespace MNetCore
{
class ServiceCollection final : public Abstract::IServiceCollection
{
  public:
    ~ServiceCollection() override = default;
};
} // namespace MNetCore