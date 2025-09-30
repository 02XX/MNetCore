#pragma once
#include "UUID.hpp"


class IUUIDGenerator
{
  public:
    virtual ~IUUIDGenerator() = default;
    virtual UUID Create() = 0;
};
