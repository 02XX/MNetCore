#pragma once
#include "Service/IServiceCollection.hpp"
using namespace MNetCore::Abstract;
namespace MNetCore
{
class ServiceCollection final : public Abstract::IServiceCollection
{
    friend class ServiceProvider;

  public:
    ~ServiceCollection() override = default;
};
} // namespace MNetCore