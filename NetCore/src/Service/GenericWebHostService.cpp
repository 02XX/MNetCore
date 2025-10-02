
#include "Service/GenericWebHostService.hpp"
#include <format>
#include <future>
#include <memory>

using namespace MNetCore::Abstract;
namespace MNetCore
{
GenericWebHostService::GenericWebHostService(std::shared_ptr<ILogger> logger,
                                             std::shared_ptr<MiddlewarePipeline> pipeline)
    : mLogger(logger), mPipeline(pipeline)
{
}
void GenericWebHostService::Start()
{
    mExecuteTask = std::async(std::launch::async, [this]() {
        muduo::net::EventLoop loop;
        muduo::net::TcpServer server(&loop, mAddress, "MNetCoreServer");
        mLoop = &loop;
        mTCPServer = &server;
        server.setConnectionCallback([this](const muduo::net::TcpConnectionPtr &conn) { this->OnConnection(conn); });
        server.setMessageCallback([this](const muduo::net::TcpConnectionPtr &conn, muduo::net::Buffer *buf,
                                         muduo::Timestamp time) { this->OnMessage(conn, buf, time); });
        server.setThreadNum(4);
        server.start();
        loop.loop();
        mLogger->LogInformation("Event loop exited.");
    });
    mLogger->LogInformation("GenericWebHostService started.");
}
void GenericWebHostService::Stop()
{
    mLoop->queueInLoop([this]() { mLoop->quit(); });
    mExecuteTask.wait();
    mLogger->LogInformation("GenericWebHostService stopped.");
}
void GenericWebHostService::OnConnection(const muduo::net::TcpConnectionPtr &conn)
{
    if (conn->connected())
    {
        // 处理新连接
        mLogger->LogInformation(std::format("New connection from {}", conn->peerAddress().toIpPort()));
        conn->getLoop()->runAfter(5, [conn]() { conn->shutdown(); });
    }
    else
    {
        // 处理断开连接
        mLogger->LogInformation(std::format("Connection from {} disconnected", conn->peerAddress().toIpPort()));
    }
}
void GenericWebHostService::OnMessage(const muduo::net::TcpConnectionPtr &conn, muduo::net::Buffer *buf,
                                      muduo::Timestamp time)
{
    // 处理消息
    auto request = mConnectionContexts[conn.get()];
    auto data = buf->peek();
    auto len = buf->readableBytes();
    auto nParsed = request.Parse(data, len); // nParsed为已解析的字节数
    buf->retrieve(nParsed);
    if (nParsed != len)
    {
        mLogger->LogError(std::format("Failed to parse HTTP request from {}, parsed {} bytes, total {} bytes",
                                      conn->peerAddress().toIpPort(), nParsed, len));
    }
    if (request.GetState() == ParseState::Complete)
    {
        mLogger->LogInformation(std::format("Received complete HTTP request from {}", conn->peerAddress().toIpPort()));
        // 处理请求
        HTTPContext context;
        context.response.SetVersion(context.request.GetHttpMajor(), context.request.GetHttpMinor());
        mPipeline->Execute(context);
        // 发送响应
        conn->send(context.response.ToString());
        context.request.Reset();
    }
}
} // namespace MNetCore