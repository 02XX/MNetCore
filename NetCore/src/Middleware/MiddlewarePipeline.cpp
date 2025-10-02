#include "Middleware/MiddlewarePipeline.hpp"

namespace MNetCore
{
void MiddlewarePipeline::Use(std::shared_ptr<IMiddleware> middleware)
{
    mMiddlewares.push_back(middleware);
}
void MiddlewarePipeline::Execute(HTTPContext &context)
{
    if (mCurrentIndex < mMiddlewares.size())
    {
        auto currentMiddleware = mMiddlewares[mCurrentIndex++];
        currentMiddleware->Invoke(context, [this, &context]() { this->Execute(context); });
    }
}
} // namespace MNetCore