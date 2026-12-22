#include <Surreal/Core/Engine.hpp>
#include <Surreal/Core/Logger.hpp>

#include <string>

namespace Surreal
{
    Engine::~Engine()
    {
        Shutdown();
    }

    bool Engine::Initialize(const EngineConfig& config)
    {
        if (m_initialized)
        {
            return true;
        }

        Logger::Write(LogLevel::Info,
            std::string("Initializing ") + std::string(config.applicationName) +
            " on " + GetPlatformName());

        if (!m_modules.Initialize())
        {
            Logger::Write(LogLevel::Critical, "Engine module initialization failed.");
            return false;
        }

        m_initialized = true;
        Logger::Write(LogLevel::Info, "Engine core initialized.");
        return true;
    }

    void Engine::Shutdown()
    {
        if (!m_initialized && !m_modules.IsInitialized())
        {
            return;
        }

        m_events.Clear();
        m_modules.Shutdown();
        Logger::Write(LogLevel::Info, "Shutdown complete.");
        m_initialized = false;
    }

    bool Engine::IsInitialized() const noexcept
    {
        return m_initialized;
    }

    Platform Engine::GetPlatform() noexcept
    {
#if defined(__ANDROID__)
        return Platform::Android;
#elif defined(_WIN32)
        return Platform::Windows;
#elif defined(__linux__)
        return Platform::Linux;
#else
        return Platform::Unknown;
#endif
    }

    const char* Engine::GetPlatformName() noexcept
    {
        switch (GetPlatform())
        {
            case Platform::Windows: return "Windows";
            case Platform::Linux:   return "Linux";
            case Platform::Android: return "Android";
            default:                return "Unknown";
        }
    }

    EventDispatcher& Engine::GetEvents() noexcept
    {
        return m_events;
    }

    ModuleManager& Engine::GetModules() noexcept
    {
        return m_modules;
    }
}
