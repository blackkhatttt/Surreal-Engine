#pragma once

#include <string_view>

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

    private:
        bool m_initialized = false;
    };
}
