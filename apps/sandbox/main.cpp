#include <Surreal/Core/Engine.hpp>
#include <Surreal/Core/Logger.hpp>
#include <Surreal/Core/Module.hpp>

#include <iostream>
#include <memory>
#include <string>

namespace
{
    struct GameStartedEvent
    {
        const char* message;
    };

    class SandboxModule final : public Surreal::Module
    {
    public:
        [[nodiscard]] const char* GetName() const noexcept override
        {
            return "SandboxModule";
        }

        bool OnInitialize() override
        {
            Surreal::Logger::Write(Surreal::LogLevel::Info,
                "Sandbox module is ready.");
            return true;
        }

        void OnShutdown() noexcept override
        {
            Surreal::Logger::Write(Surreal::LogLevel::Info,
                "Sandbox module stopped.");
        }
    };
}

int main()
{
    Surreal::Engine engine;
    engine.GetModules().RegisterModule(std::make_unique<SandboxModule>());

    if (!engine.Initialize({ "Surreal Engine Sandbox" }))
    {
        Surreal::Logger::Write(Surreal::LogLevel::Critical,
            "Failed to initialize engine.");
        return 1;
    }

    engine.GetEvents().Subscribe<GameStartedEvent>(
        [](const GameStartedEvent& event)
        {
            Surreal::Logger::Write(Surreal::LogLevel::Info, event.message);
        });

    engine.GetEvents().Publish(GameStartedEvent{
        "Typed event system is working."
    });

    Surreal::Logger::Write(Surreal::LogLevel::Info,
        std::string("Running on ") + Surreal::Engine::GetPlatformName());

    engine.Shutdown();
    return 0;
}
