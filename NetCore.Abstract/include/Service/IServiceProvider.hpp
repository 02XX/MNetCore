#pragma once
#include "Service/IServiceCollection.hpp"
#include <any>
#include <boost/di/extension/injections/extensible_injector.hpp>
#include <future>
#include <memory>
#include <typeindex>

namespace MNetCore::Abstract
{
class IServiceProvider
{
  private:
    std::shared_ptr<di::extension::runtime_injector> injector{};

  protected:
    IServiceProvider() = default;

  public:
    IServiceProvider(std::unique_ptr<IServiceCollection> serviceCollection)
    {
        injector = std::move(serviceCollection->injector);
    }
    virtual ~IServiceProvider() = default;
    template <class TInterface> std::shared_ptr<TInterface> GetRequiredService()
    {
        return injector->create<std::shared_ptr<TInterface>>();
    }
    template <class TInterface> std::shared_ptr<TInterface> GetService()
    {
        return injector->create<std::shared_ptr<TInterface>>();
    }
    std::unique_ptr<IServiceProvider> CreateScope()
    {
        auto childServiceProvider = std::unique_ptr<IServiceProvider>(new IServiceProvider());
        childServiceProvider->injector = injector;
        return childServiceProvider;
    }
};
} // namespace MNetCore::Abstract
