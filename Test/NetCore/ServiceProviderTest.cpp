#include "Service/ServiceProvider.hpp"
#include "Service/ServiceCollection.hpp"
#include "gtest/gtest.h"
#include <gtest/gtest.h>
#include <memory>
#include <utility>
using namespace MNetCore;
using namespace MNetCore::Abstract;
static int id = 0;
class IFoo
{
  public:
    virtual ~IFoo() = default;
    virtual int GetValue() = 0;
    virtual int GetID() = 0;
};
class Foo : public IFoo
{
  public:
    int id;
    Foo()
    {
        id = ++::id;
    }
    int GetValue() override
    {
        return 42;
    }
    int GetID() override
    {
        return id;
    }
};
TEST(ServiceProviderTest, GetService)
{
    auto serviceCollection = std::make_unique<ServiceCollection>();
    serviceCollection->AddSingleton<IFoo, Foo>();
    auto serviceProvider = std::make_unique<ServiceProvider>(std::move(serviceCollection));
    auto foo = serviceProvider->GetService<IFoo>();
    ASSERT_EQ(foo->GetValue(), 42);
}

TEST(ServiceProviderTest, Singleton_0)
{
    auto serviceCollection = std::make_unique<ServiceCollection>();
    serviceCollection->AddSingleton<IFoo, Foo>();
    auto serviceProvider = std::make_unique<ServiceProvider>(std::move(serviceCollection));
    auto foo1 = serviceProvider->GetService<IFoo>();
    auto foo2 = serviceProvider->GetService<IFoo>();
    ASSERT_EQ(foo1->GetID(), foo2->GetID());
}
TEST(ServiceProviderTest, Singleton_1)
{
    auto serviceCollection = std::make_unique<ServiceCollection>();
    serviceCollection->AddSingleton<IFoo, Foo>();
    auto serviceProvider = std::make_unique<ServiceProvider>(std::move(serviceCollection));
    auto foo1 = serviceProvider->GetService<IFoo>();
    auto scopedProvider = serviceProvider->CreateScope();
    auto foo2 = scopedProvider->GetService<IFoo>();
    ASSERT_EQ(foo1->GetID(), foo2->GetID());
}
TEST(ServiceProviderTest, Singleton_2)
{
    auto serviceCollection = std::make_unique<ServiceCollection>();
    serviceCollection->AddSingleton<IFoo, Foo>();
    auto serviceProvider = std::make_unique<ServiceProvider>(std::move(serviceCollection));
    auto foo1 = serviceProvider->GetService<IFoo>();
    auto scopedProvider1 = serviceProvider->CreateScope();
    auto foo2 = scopedProvider1->GetService<IFoo>();
    auto scopedProvider2 = serviceProvider->CreateScope();
    auto foo3 = scopedProvider2->GetService<IFoo>();
    ASSERT_EQ(foo1->GetID(), foo2->GetID());
    ASSERT_EQ(foo1->GetID(), foo3->GetID());
}
TEST(ServiceProviderTest, Transient_0)
{
    auto serviceCollection = std::make_unique<ServiceCollection>();
    serviceCollection->AddTransient<IFoo, Foo>();
    auto serviceProvider = std::make_unique<ServiceProvider>(std::move(serviceCollection));
    auto foo1 = serviceProvider->GetService<IFoo>();
    auto foo2 = serviceProvider->GetService<IFoo>();
    ASSERT_NE(foo1->GetID(), foo2->GetID());
}
TEST(ServiceProviderTest, Transient_1)
{
    auto serviceCollection = std::make_unique<ServiceCollection>();
    serviceCollection->AddTransient<IFoo, Foo>();
    auto serviceProvider = std::make_unique<ServiceProvider>(std::move(serviceCollection));
    auto foo1 = serviceProvider->GetService<IFoo>();
    auto scopedProvider = serviceProvider->CreateScope();
    auto foo2 = scopedProvider->GetService<IFoo>();
    ASSERT_NE(foo1->GetID(), foo2->GetID());
}
TEST(ServiceProviderTest, Scoped)
{
    auto serviceCollection = std::make_unique<ServiceCollection>();
    serviceCollection->AddScoped<IFoo, Foo>();
    auto serviceProvider = std::make_unique<ServiceProvider>(std::move(serviceCollection));
    auto foo1 = serviceProvider->GetService<IFoo>();
    auto foo2 = serviceProvider->GetService<IFoo>();
    ASSERT_EQ(foo1->GetID(), foo2->GetID());
    auto scopedProvider1 = serviceProvider->CreateScope();
    auto foo3 = scopedProvider1->GetService<IFoo>();
    auto foo4 = scopedProvider1->GetService<IFoo>();
    auto scopedProvider2 = serviceProvider->CreateScope();
    auto foo5 = scopedProvider2->GetService<IFoo>();
    auto foo6 = scopedProvider2->GetService<IFoo>();
    ASSERT_EQ(foo3->GetID(), foo4->GetID());
    ASSERT_EQ(foo5->GetID(), foo6->GetID());

    ASSERT_NE(foo1->GetID(), foo3->GetID());
    ASSERT_NE(foo1->GetID(), foo5->GetID());
    ASSERT_NE(foo3->GetID(), foo5->GetID());
}