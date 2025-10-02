#pragma once
#include "Host/IHost.hpp"
#include "Host/WebApplicationBuilder.hpp"
#include "Middleware/MiddlewarePipeline.hpp"
#include <concepts>
#include <memory>
using namespace MNetCore::Abstract;
namespace MNetCore
{
class WebApplication final : public virtual IHost
{
  private:
    std::shared_ptr<IHost> mHost{};
    std::shared_ptr<MiddlewarePipeline> mPipeline{};

  public:
    WebApplication(std::shared_ptr<IHost> host, std::shared_ptr<MiddlewarePipeline> pipeline)
        : mHost(host), mPipeline(pipeline)
    {
    }
    ~WebApplication() override = default;
    void Start() override
    {
        mHost->Start();
    }
    void Stop() override
    {
        mHost->Stop();
    }
    void Run()
    {
        Start();
        Stop();
    }
    std::shared_ptr<IServiceProvider> GetServiceProvider() const override
    {
        return mHost->GetServiceProvider();
    }
    template <std::derived_from<IMiddleware> TMiddleware> void Use()
    {
        auto middleware = GetServiceProvider()->GetService<TMiddleware>();
        mPipeline->Use(middleware);
    }
    static std::shared_ptr<WebApplicationBuilder> CreateBuilder()
    {
        return std::make_shared<WebApplicationBuilder>();
    }
};
} // namespace MNetCore