
#include "Service/BackgroundService.hpp"

namespace MNetCore
{

void BackgroundService::Start()
{
    mExecuteThread = std::jthread([this](std::stop_token token) { this->Execute(token); });
}
void BackgroundService::Stop()
{
    mExecuteThread.request_stop();
    if (mExecuteThread.joinable())
        mExecuteThread.join();
}
} // namespace MNetCore