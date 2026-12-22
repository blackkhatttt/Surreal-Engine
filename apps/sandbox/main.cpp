#include <Surreal/Core/Engine.hpp>

#include <iostream>

int main()
{
    Surreal::Engine engine;

    if (!engine.Initialize({ "Surreal Engine Sandbox" }))
    {
        std::cerr << "[Surreal] Failed to initialize engine.\n";
        return 1;
    }

    std::cout << "[Surreal] Core is running. Platform: "
              << Surreal::Engine::GetPlatformName() << '\n';

    engine.Shutdown();
    return 0;
}
