#pragma once
#include "IUUIDGenerator.hpp"
#include "UUID.hpp"


class UUIDv7Generator : public IUUIDGenerator
{
  public:
    ~UUIDv7Generator() override = default;
    UUID Create() override;
};
