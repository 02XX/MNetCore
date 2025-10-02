#pragma once
#include "Middleware/IMiddleware.hpp"
#include <cstddef>
#include <memory>
#include <vector>
namespace MNetCore
{
class MiddlewarePipeline
{
  public:
    void Use(std::shared_ptr<IMiddleware> middleware);
    void Execute(HTTPContext &context);

  private:
    std::vector<std::shared_ptr<IMiddleware>> mMiddlewares{};
    void ExecuteInternal(HTTPContext &context, size_t &index);
};
} // namespace MNetCore