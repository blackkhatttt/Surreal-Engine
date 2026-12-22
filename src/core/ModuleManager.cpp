#include <Surreal/Core/ModuleManager.hpp>
#include <Surreal/Core/Logger.hpp>

#include <string>

namespace Surreal
{
    ModuleManager::~ModuleManager()
    {
        Shutdown();
    }

    bool ModuleManager::RegisterModule(std::unique_ptr<Module> module)
    {
        if (m_initialized || !module || module->GetName() == nullptr)
        {
            return false;
        }

        const std::string name = module->GetName();
        for (const auto& existing : m_modules)
        {
            if (name == existing->GetName())
            {
                Logger::Write(LogLevel::Warning, "Duplicate module rejected: " + name);
                return false;
            }
        }

        m_modules.push_back(std::move(module));
        return true;
    }

    bool ModuleManager::Initialize()
    {
        if (m_initialized)
        {
            return true;
        }

        for (auto& module : m_modules)
        {
            Logger::Write(LogLevel::Info,
                std::string("Initializing module: ") + module->GetName());

            if (!module->OnInitialize())
            {
                Logger::Write(LogLevel::Error,
                    std::string("Module initialization failed: ") + module->GetName());
                Shutdown();
                return false;
            }

            ++m_initializedCount;
        }

        m_initialized = true;
        return true;
    }

    void ModuleManager::Shutdown() noexcept
    {
        while (m_initializedCount > 0)
        {
            --m_initializedCount;
            m_modules[m_initializedCount]->OnShutdown();
        }

        m_initialized = false;
    }

    bool ModuleManager::IsInitialized() const noexcept
    {
        return m_initialized;
    }

    std::size_t ModuleManager::GetModuleCount() const noexcept
    {
        return m_modules.size();
    }
}
