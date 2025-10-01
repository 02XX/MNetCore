#pragma once
#include "Service/ILogger.hpp"
#include <spdlog/sinks/stdout_color_sinks.h>
using namespace MNetCore::Abstract;
namespace MNetCore
{
class ConsoleLogger final : public ILogger
{
  private:
    std::shared_ptr<spdlog::logger> mLogger;
    std::shared_ptr<spdlog::sinks::stdout_color_sink_mt> mConsoleSink;

  public:
    ConsoleLogger();
    ~ConsoleLogger() override = default;
    void Log(LogLevel level, const std::string &message,
             const std::source_location &loc = std::source_location::current()) override;
    void LogTrace(const std::string &message,
                  const std::source_location &loc = std::source_location::current()) override;
    void LogDebug(const std::string &message,
                  const std::source_location &loc = std::source_location::current()) override;
    void LogInformation(const std::string &message,
                        const std::source_location &loc = std::source_location::current()) override;
    void LogWarning(const std::string &message,
                    const std::source_location &loc = std::source_location::current()) override;
    void LogError(const std::string &message,
                  const std::source_location &loc = std::source_location::current()) override;
    void LogCritical(const std::string &message,
                     const std::source_location &loc = std::source_location::current()) override;
};
} // namespace MNetCore
