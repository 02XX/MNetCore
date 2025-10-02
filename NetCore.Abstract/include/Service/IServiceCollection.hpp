#pragma once
#include <Hypodermic/Hypodermic.h>
#include <concepts>
#include <functional>
#include <memory>
#include <vector>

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

  public:
    Hypodermic::ContainerBuilder mContainerBuilder;
    std::vector<std::function<void(Hypodermic::Container &, Hypodermic::ContainerBuilder &)>> mSingletonFactories;

  public:
    virtual ~IServiceCollection() = default;
    template <class TInterface, std::derived_from<TInterface> TImplement> void AddService(ServiceLifetime lifetime)
    {
        switch (lifetime)
        {
        case ServiceLifetime::Singleton:
            mContainerBuilder.registerType<TImplement>().template as<TInterface>().singleInstance();
            mSingletonFactories.push_back([](Hypodermic::Container &root, Hypodermic::ContainerBuilder &childBuilder) {
                auto instance = root.resolve<TInterface>();
                childBuilder.registerInstance(instance);
            });
            break;
        case ServiceLifetime::Scoped:
            mContainerBuilder.registerType<TImplement>().template as<TInterface>().singleInstance();
            break;
        case ServiceLifetime::Transient:
            mContainerBuilder.registerType<TImplement>().template as<TInterface>();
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
