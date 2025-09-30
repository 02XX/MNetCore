#pragma once
#include <string>
namespace MNetCore::Services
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
    virtual void Log(LogLevel level, const std::string &message) = 0;
};
} // namespace MNetCore::Services