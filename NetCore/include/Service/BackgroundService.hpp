#pragma once
#include "Host/IHostedService.hpp"
#include <thread>

using namespace MNetCore::Abstract;
namespace MNetCore
{
class BackgroundService : public virtual IHostedService
{
  private:
    std::jthread mExecuteThread{};

  protected:
    virtual void Execute(std::stop_token token) = 0;

  public:
    ~BackgroundService() override = default;
    void Start() override;
    void Stop() override;
};
} // namespace MNetCore