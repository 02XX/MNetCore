#include <Hypodermic/Hypodermic.h>
#include <gtest/gtest.h>
#include <iostream>
#include <memory>
class IAnimal
{
  public:
    virtual ~IAnimal() = default;
    virtual std::string Speak() = 0;
    virtual int GetID() = 0;
};
static int id = 0;
class IFood
{
  public:
    virtual ~IFood() = default;
    virtual std::string GetName() = 0;
    virtual int GetID() = 0;
};
class DogFood : public IFood
{
  public:
    int id;
    DogFood()
    {
        id = ++::id;
    }
    int GetID() override
    {
        return id;
    }
    std::string GetName() override
    {
        std::cout << "Dog Food id: " << id << std::endl;
        return "Dog Food";
    }
};
class Dog : public IAnimal
{
  public:
    int id;
    std::shared_ptr<IFood> food;
    Dog(std::shared_ptr<IFood> food) : food(food)
    {
        id = ++::id;
    }
    std::string Speak() override
    {
        std::cout << "Dog id: " << id << " eats " << food->GetName() << std::endl;
        return "Woof!";
    }
    int GetID() override
    {
        return id;
    }
};

TEST(HypodermicTest, Singleton_0)
{
    Hypodermic::ContainerBuilder builder;
    builder.registerType<Dog>().as<IAnimal>().singleInstance();
    builder.registerType<DogFood>().as<IFood>().singleInstance();
    auto container = builder.build();
    auto animal1 = container->resolve<IAnimal>();
    auto animal2 = container->resolve<IAnimal>();
    // animal1->Speak();
    // animal2->Speak();
    EXPECT_EQ(animal1->GetID(), animal2->GetID());
}
TEST(HypodermicTest, Singleton_1)
{
    Hypodermic::ContainerBuilder builder;
    builder.registerType<Dog>().as<IAnimal>().singleInstance();
    builder.registerType<DogFood>().as<IFood>().singleInstance();
    auto container = builder.build();
    auto animal1 = container->resolve<IAnimal>();

    auto tempContainer = builder.build();
    Hypodermic::ContainerBuilder builder2;
    builder2.registerInstance(container->resolve<IAnimal>());
    auto childContainer = builder2.buildNestedContainerFrom(*tempContainer);
    auto animal2 = childContainer->resolve<IAnimal>();

    EXPECT_EQ(animal1->GetID(), animal2->GetID());
}