#include <Surreal/Core/Engine.hpp>

#include <iostream>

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

        std::cout << "[Surreal] Initializing " << config.applicationName
                  << " on " << GetPlatformName() << '\n';

        // Core services will be initialized here in later milestones.
        m_initialized = true;
        return true;
    }

    void Engine::Shutdown()
    {
        if (!m_initialized)
        {
            return;
        }

        // Core services will be shut down here in reverse initialization order.
        std::cout << "[Surreal] Shutdown complete\n";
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
}
