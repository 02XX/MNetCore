# MNetCore

HTTP服务框架

## 核心功能

- 类似ASP.NET Core的依赖注入框架
- 支持HostedService和BackgroundService服务
- 自定义中间件
- 静态和动态路由
- RESTful风格的最小API
- 支持高并发（基于Muduo库）

## 快速开始

```CPP
    auto builder = WebApplication::CreateBuilder();
    auto app = builder->Build();
    auto endpointSource = app->GetServiceProvider()->GetService<EndpointSource>();
    endpointSource->AddEndpoint(std::make_shared<Endpoint>("/hellow", Method::GET, [](HTTPContext &context) {
        context.Response.SetHeader("Content-Type", "text/plain");
        context.Response.SetBody("Hello!");
        context.Response.SetStatus(HTTPSResponseStatus::OK);
    }));
    app->Use<EndpointRoutingMiddleware>();
    app->Use<EndpointMiddleware>();
    app->Run();
```

### 要求

#### Boost

```shell
sudo apt-get install libboost-all-dev
```

#### muduo

```shell
git clone https://github.com/chenshuo/muduo
./build.sh
./build.sh install
cd ../build/release-install-cpp11
cd include && sudo cp -r ./muduo/ /usr/include/ && cd ..
cd lib && sudo cp * /usr/local/lib/ && cd ..
```

### 编译

## 项目结构

## 如何贡献

1. 提交 [Issue](https://github.com/02XX/MEngineV4/issues) 说明问题或建议
2. Fork 项目并创建功能分支
3. 确保代码符合 clang-format 规范
4. 提交 Pull Request 并关联 Issue

## 许可证

GNU General Public License v3. - 详见[LICENSE](LICENSE)文件
