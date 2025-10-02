#pragma once
#include "Host/IHostedService.hpp"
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
    std::vector<std::function<std::shared_ptr<IHostedService>(Hypodermic::Container &)>> mHostedServiceFactories;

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
    template <class TImplement> void AddService(ServiceLifetime lifetime)
    {
        switch (lifetime)
        {
        case ServiceLifetime::Singleton:
            mContainerBuilder.registerType<TImplement>().singleInstance();
            mSingletonFactories.push_back([](Hypodermic::Container &root, Hypodermic::ContainerBuilder &childBuilder) {
                auto instance = root.resolve<TImplement>();
                childBuilder.registerInstance(instance);
            });
            break;
        case ServiceLifetime::Scoped:
            mContainerBuilder.registerType<TImplement>().singleInstance();
            break;
        case ServiceLifetime::Transient:
            mContainerBuilder.registerType<TImplement>();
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
    template <class TImplement> void AddSingleton()
    {
        AddService<TImplement>(ServiceLifetime::Singleton);
    }
    template <class TImplement> void AddScoped()
    {
        AddService<TImplement>(ServiceLifetime::Scoped);
    }
    template <class TImplement> void AddTransient()
    {
        AddService<TImplement>(ServiceLifetime::Transient);
    }
    template <class TInterface, std::derived_from<TInterface> TImplement>
    void AddSingleton(std::shared_ptr<TImplement> instance)
    {
        mContainerBuilder.registerType<TImplement>()
            .template with<TInterface>(instance)
            .template as<TInterface>()
            .singleInstance();
        mSingletonFactories.push_back([instance](Hypodermic::Container &, Hypodermic::ContainerBuilder &childBuilder) {
            childBuilder.registerInstance(instance);
        });
    }

    template <std::derived_from<IHostedService> TImplement> void AddHostedService()
    {
        mContainerBuilder.registerType<TImplement>().singleInstance();
        mSingletonFactories.push_back([](Hypodermic::Container &root, Hypodermic::ContainerBuilder &childBuilder) {
            auto instance = root.resolve<TImplement>();
            childBuilder.registerInstance(instance);
        });
        mHostedServiceFactories.push_back(
            [](Hypodermic::Container &container) { return container.resolve<TImplement>(); });
    }
};
} // namespace MNetCore::Abstract
