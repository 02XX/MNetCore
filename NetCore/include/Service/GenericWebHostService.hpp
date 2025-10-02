#pragma once
#include "Host/IHostApplicationLifetime.hpp"
#include "Host/IHostedService.hpp"
#include "Middleware/MiddlewarePipeline.hpp"
#include "Service/ILogger.hpp"
#include <future>
#include <memory>
#include <muduo/net/EventLoop.h>
#include <muduo/net/TcpConnection.h>
#include <muduo/net/TcpServer.h>
#include <stop_token>
using namespace MNetCore::Abstract;
namespace MNetCore
{
class GenericWebHostService final : public virtual IHostedService
{
  private:
    // DI
    std::shared_ptr<ILogger> mLogger{};
    std::shared_ptr<MiddlewarePipeline> mPipeline{};

  private:
    muduo::net::EventLoop *mLoop{};
    muduo::net::TcpServer *mTCPServer{};
    muduo::net::InetAddress mAddress{"0.0.0.0", 8080};
    std::unordered_map<const muduo::net::TcpConnection *, HTTPRequest> mConnectionContexts{};
    std::future<void> mExecuteTask{};
    void OnConnection(const muduo::net::TcpConnectionPtr &conn);
    void OnMessage(const muduo::net::TcpConnectionPtr &conn, muduo::net::Buffer *buf, muduo::Timestamp time);

  public:
    GenericWebHostService(std::shared_ptr<ILogger> logger, std::shared_ptr<MiddlewarePipeline> pipeline);
    ~GenericWebHostService() override = default;
    void Start() override;
    void Stop() override;
};
} // namespace MNetCore