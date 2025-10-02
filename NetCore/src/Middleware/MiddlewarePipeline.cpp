#include "Middleware/MiddlewarePipeline.hpp"

namespace MNetCore
{
void MiddlewarePipeline::Use(std::shared_ptr<IMiddleware> middleware)
{
    mMiddlewares.push_back(middleware);
}
void MiddlewarePipeline::Execute(HTTPContext &context)
{
    size_t index = 0;
    ExecuteInternal(context, index);
}
void MiddlewarePipeline::ExecuteInternal(HTTPContext &context, size_t &index)
{
    if (index < mMiddlewares.size())
    {
        auto currentMiddleware = mMiddlewares[index++];
        currentMiddleware->Invoke(context, [this, &context, &index]() { this->ExecuteInternal(context, index); });
    }
}
} // namespace MNetCore