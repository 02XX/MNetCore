#pragma once
#include <source_location>
#include <string>
namespace MNetCore::Abstract
{
enum class LogLevel
{
    Trace,
    Debug,
    Information,
    Warning,
    Error,
    Critical,
    None
};
class ILogger
{
  public:
    virtual ~ILogger() = default;
    virtual void Log(LogLevel level, const std::string &message,
                     const std::source_location &loc = std::source_location::current()) = 0;
    virtual void LogTrace(const std::string &message,
                          const std::source_location &loc = std::source_location::current()) = 0;
    virtual void LogDebug(const std::string &message,
                          const std::source_location &loc = std::source_location::current()) = 0;
    virtual void LogInformation(const std::string &message,
                                const std::source_location &loc = std::source_location::current()) = 0;
    virtual void LogWarning(const std::string &message,
                            const std::source_location &loc = std::source_location::current()) = 0;
    virtual void LogError(const std::string &message,
                          const std::source_location &loc = std::source_location::current()) = 0;
    virtual void LogCritical(const std::string &message,
                             const std::source_location &loc = std::source_location::current()) = 0;
};
} // namespace MNetCore::Abstract