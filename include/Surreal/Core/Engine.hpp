#pragma once

#include <string_view>

#include <Surreal/Core/EventDispatcher.hpp>
#include <Surreal/Core/ModuleManager.hpp>

namespace Surreal
{
    enum class Platform
    {
        Windows,
        Linux,
        Android,
        Unknown
    };

    struct EngineConfig
    {
        std::string_view applicationName = "Surreal Application";
    };

    class Engine final
    {
    public:
        Engine() = default;
        ~Engine();

        Engine(const Engine&) = delete;
        Engine& operator=(const Engine&) = delete;

        bool Initialize(const EngineConfig& config = {});
        void Shutdown();

        [[nodiscard]] bool IsInitialized() const noexcept;
        [[nodiscard]] static Platform GetPlatform() noexcept;
        [[nodiscard]] static const char* GetPlatformName() noexcept;

        [[nodiscard]] EventDispatcher& GetEvents() noexcept;
        [[nodiscard]] ModuleManager& GetModules() noexcept;

    private:
        EventDispatcher m_events;
        ModuleManager m_modules;
        bool m_initialized = false;
    };
}
