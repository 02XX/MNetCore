#include "UUIDGenerator.hpp"


UUIDGenerator::UUIDGenerator()
{
    mUUIDGenerator = std::make_unique<UUIDv7Generator>();
}
UUIDGenerator &UUIDGenerator::Instance()
{
    static UUIDGenerator instance;
    return instance;
}
UUID UUIDGenerator::Create()
{
    return mUUIDGenerator->Create();
}
