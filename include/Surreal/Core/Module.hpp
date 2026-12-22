#pragma once

namespace Surreal
{
    class Module
    {
    public:
        virtual ~Module() = default;

        [[nodiscard]] virtual const char* GetName() const noexcept = 0;
        virtual bool OnInitialize() { return true; }
        virtual void OnShutdown() noexcept {}
    };
}
