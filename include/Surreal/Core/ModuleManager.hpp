#pragma once

#include <memory>
#include <vector>

#include <Surreal/Core/Module.hpp>

namespace Surreal
{
    class ModuleManager final
    {
    public:
        ModuleManager() = default;
        ~ModuleManager();

        ModuleManager(const ModuleManager&) = delete;
        ModuleManager& operator=(const ModuleManager&) = delete;

        bool RegisterModule(std::unique_ptr<Module> module);
        bool Initialize();
        void Shutdown() noexcept;

        [[nodiscard]] bool IsInitialized() const noexcept;
        [[nodiscard]] std::size_t GetModuleCount() const noexcept;

    private:
        std::vector<std::unique_ptr<Module>> m_modules;
        std::size_t m_initializedCount = 0;
        bool m_initialized = false;
    };
}
