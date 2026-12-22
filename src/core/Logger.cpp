#include <Surreal/Core/Logger.hpp>

#include <atomic>
#include <iostream>
#include <mutex>

namespace Surreal
{
    namespace
    {
        std::atomic<LogLevel> g_minimumLevel{LogLevel::Trace};
        std::mutex g_logMutex;

        const char* ToString(LogLevel level) noexcept
        {
            switch (level)
            {
                case LogLevel::Trace:    return "TRACE";
                case LogLevel::Info:     return "INFO";
                case LogLevel::Warning:  return "WARN";
                case LogLevel::Error:    return "ERROR";
                case LogLevel::Critical: return "CRITICAL";
                default:                 return "UNKNOWN";
            }
        }
    }

    void Logger::SetMinimumLevel(LogLevel level) noexcept
    {
        g_minimumLevel.store(level, std::memory_order_relaxed);
    }

    LogLevel Logger::GetMinimumLevel() noexcept
    {
        return g_minimumLevel.load(std::memory_order_relaxed);
    }

    void Logger::Write(LogLevel level, std::string_view message)
    {
        if (level < GetMinimumLevel())
        {
            return;
        }

        std::lock_guard<std::mutex> lock(g_logMutex);
        std::ostream& output =
            level >= LogLevel::Error ? std::cerr : std::cout;

        output << "[Surreal][" << ToString(level) << "] "
               << message << '\n';
    }
}
