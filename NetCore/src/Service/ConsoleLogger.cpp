#include "Service/ConsoleLogger.hpp"
#include <format>
#include <spdlog/async.h>
namespace std
{
template <> struct formatter<MNetCore::Abstract::LogLevel>
{
    // 解析格式化参数（这里不需要，直接返回迭代器）
    constexpr auto parse(format_parse_context &ctx)
    {
        return ctx.begin();
    }

    // 格式化 LogLevel 为字符串
    auto format(MNetCore::Abstract::LogLevel level, format_context &ctx) const
    {
        std::string_view name;
        switch (level)
        {
        case MNetCore::Abstract::LogLevel::Trace:
            name = "Trace";
            break;
        case MNetCore::Abstract::LogLevel::Debug:
            name = "Debug";
            break;
        case MNetCore::Abstract::LogLevel::Information:
            name = "Information";
            break;
        case MNetCore::Abstract::LogLevel::Warning:
            name = "Warning";
            break;
        case MNetCore::Abstract::LogLevel::Error:
            name = "Error";
            break;
        case MNetCore::Abstract::LogLevel::Critical:
            name = "Critical";
            break;
        case MNetCore::Abstract::LogLevel::None:
            name = "None";
            break;
        default:
            name = "Unknown";
            break;
        }
        return format_to(ctx.out(), "{}", name);
    }
};
} // namespace std
namespace MNetCore
{
ConsoleLogger::ConsoleLogger()
{
    spdlog::init_thread_pool(8192, 1);
    mConsoleSink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
    mLogger = std::make_shared<spdlog::async_logger>("ConsoleLogger", spdlog::sinks_init_list{mConsoleSink},
                                                     spdlog::thread_pool(), spdlog::async_overflow_policy::block);
    std::string pattern = "%^[%Y-%m-%d %H:%M:%S.%e] [%20s:%-4#] [%l]: %v%$";
    mLogger->set_pattern(pattern);
}
void ConsoleLogger::Log(LogLevel level, const std::string &message, const std::source_location &loc)
{
    switch (level)
    {
    case LogLevel::Trace:
        mLogger->log(spdlog::source_loc{loc.file_name(), static_cast<int>(loc.line()), loc.function_name()},
                     spdlog::level::trace, message);
        break;
    case LogLevel::Debug:
        mLogger->log(spdlog::source_loc{loc.file_name(), static_cast<int>(loc.line()), loc.function_name()},
                     spdlog::level::debug, message);
        break;
    case LogLevel::Information:
        mLogger->log(spdlog::source_loc{loc.file_name(), static_cast<int>(loc.line()), loc.function_name()},
                     spdlog::level::info, message);
        break;
    case LogLevel::Warning:
        mLogger->log(spdlog::source_loc{loc.file_name(), static_cast<int>(loc.line()), loc.function_name()},
                     spdlog::level::warn, message);
        break;
    case LogLevel::Error:
        mLogger->log(spdlog::source_loc{loc.file_name(), static_cast<int>(loc.line()), loc.function_name()},
                     spdlog::level::err, message);
        break;
    case LogLevel::Critical:
        mLogger->log(spdlog::source_loc{loc.file_name(), static_cast<int>(loc.line()), loc.function_name()},
                     spdlog::level::critical, message);
        break;
    case LogLevel::None:
        LogError(std::format("UnKnow logger level {}", level));
        break;
    }
}
void ConsoleLogger::LogTrace(const std::string &message, const std::source_location &loc)
{
    Log(LogLevel::Trace, message, loc);
}
void ConsoleLogger::LogDebug(const std::string &message, const std::source_location &loc)
{
    Log(LogLevel::Debug, message, loc);
}
void ConsoleLogger::LogInformation(const std::string &message, const std::source_location &loc)
{
    Log(LogLevel::Information, message, loc);
}
void ConsoleLogger::LogWarning(const std::string &message, const std::source_location &loc)
{
    Log(LogLevel::Warning, message, loc);
}
void ConsoleLogger::LogError(const std::string &message, const std::source_location &loc)
{
    Log(LogLevel::Error, message, loc);
}
void ConsoleLogger::LogCritical(const std::string &message, const std::source_location &loc)
{
    Log(LogLevel::Critical, message, loc);
}
} // namespace MNetCore
