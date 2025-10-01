#pragma once
#include "Service/IServiceCollection.hpp"
#include <any>
#include <functional>
#include <typeindex>
using namespace MNetCore::Abstract;
namespace MNetCore
{
struct ServiceDescriptor
{
    std::type_index serviceType;
    std::function<std::any()> factory;
    ServiceLifetime lifetime;
};
} // namespace MNetCore
