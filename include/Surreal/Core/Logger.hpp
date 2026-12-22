#pragma once

#include <string_view>

namespace Surreal
{
    enum class LogLevel
    {
        Trace = 0,
        Info,
        Warning,
        Error,
        Critical
    };

    class Logger final
    {
    public:
        static void SetMinimumLevel(LogLevel level) noexcept;
        [[nodiscard]] static LogLevel GetMinimumLevel() noexcept;
        static void Write(LogLevel level, std::string_view message);
    };
}
