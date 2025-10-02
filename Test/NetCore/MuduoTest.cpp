#include <chrono>
#include <future>
#include <gtest/gtest.h>
#include <iostream>
#include <muduo/net/EventLoop.h>
#include <muduo/net/TcpServer.h>
#include <thread>

TEST(MuduoTest, Quit)
{
    muduo::net::EventLoop *loopPtr = nullptr;

    // loop 线程
    auto task = std::async(std::launch::async, [&]() {
        muduo::net::EventLoop loop;
        loopPtr = &loop;

        muduo::net::InetAddress addr{"0.0.0.0", 8080};
        muduo::net::TcpServer server(&loop, addr, "Server");
        server.setThreadNum(4);
        server.start();

        loop.loop(); // 阻塞运行
    });

    // 控制线程
    auto controller = std::async(std::launch::async, [&]() {
        std::this_thread::sleep_for(std::chrono::seconds(5));

        // 跨线程安全调用 queueInLoop
        loopPtr->queueInLoop([loop = loopPtr]() {
            std::cout << "quit called" << std::endl;
            loop->quit(); // 一定在 loop 所属线程执行
        });
    });

    controller.wait();
    task.wait();
}
