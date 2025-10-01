#include "Service/IServiceProvider.hpp"
#include "Service/ServiceCollection.hpp"
#include "gtest/gtest.h"
#include <gtest/gtest.h>
#include <memory>
#include <utility>
using namespace MNetCore;
using namespace MNetCore::Abstract;
class IFoo
{
  public:
    virtual ~IFoo() = default;
    virtual int GetValue() = 0;
};
class Foo : public IFoo
{
  public:
    int GetValue() override
    {
        return 42;
    }
};
TEST(ServiceCollectionTest, AddService)
{
    auto serviceCollection = std::make_unique<IServiceCollection>();
    serviceCollection->AddSingleton<IFoo, Foo>();
}
TEST(ServiceProviderTest, GetService)
{
    auto serviceCollection = std::make_unique<IServiceCollection>();
    serviceCollection->AddSingleton<IFoo, Foo>();
    auto serviceProvider = std::make_unique<IServiceProvider>(std::move(serviceCollection));
    auto foo = serviceProvider->GetService<IFoo>();
    ASSERT_EQ(foo->GetValue(), 42);
}