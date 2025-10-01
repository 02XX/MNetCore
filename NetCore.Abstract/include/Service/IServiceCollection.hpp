#pragma once
#include <boost/di.hpp>
#include <boost/di/extension/injector.hpp>
#include <boost/di/extension/scopes/scoped.hpp>
#include <concepts>
#include <memory>
using namespace boost;
namespace MNetCore::Abstract
{
enum class ServiceLifetime
{
    Singleton,
    Transient,
    Scoped
};
class IServiceCollection
{
    friend class IServiceProvider;

  protected:
    std::unique_ptr<di::extension::runtime_injector> injector = std::make_unique<di::extension::runtime_injector>();

  public:
    virtual ~IServiceCollection() = default;
    template <class TInterface, std::derived_from<TInterface> TImplement> void AddService(ServiceLifetime lifetime)
    {
        switch (lifetime)
        {
        case ServiceLifetime::Singleton:
            injector->install(di::bind<TInterface>.template to<TImplement>().in(di::singleton));
            break;
        case ServiceLifetime::Scoped:
            injector->install(di::bind<TInterface>.template to<TImplement>().in(di::singleton));
            break;
        case ServiceLifetime::Transient:
            injector->install(di::bind<TInterface>.template to<TImplement>().in(di::unique));
            break;
        default:
            break;
        }
    }
    template <class TInterface, std::derived_from<TInterface> TImplement> void AddSingleton()
    {
        AddService<TInterface, TImplement>(ServiceLifetime::Singleton);
    }
    template <class TInterface, std::derived_from<TInterface> TImplement> void AddScoped()
    {
        AddService<TInterface, TImplement>(ServiceLifetime::Scoped);
    }
    template <class TInterface, std::derived_from<TInterface> TImplement> void AddTransient()
    {
        AddService<TInterface, TImplement>(ServiceLifetime::Transient);
    }
};
} // namespace MNetCore::Abstract
