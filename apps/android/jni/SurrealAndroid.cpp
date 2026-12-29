#include <Surreal/Core/Engine.hpp>
#include <Surreal/Core/Logger.hpp>

#include <jni.h>

#include <memory>
#include <string>

namespace
{
    std::unique_ptr<Surreal::Engine> g_engine;
    std::string g_status = "Engine is not running.";

    struct CoreCheckEvent
    {
        int value;
    };

    std::string BuildStatus()
    {
        if (!g_engine || !g_engine->IsInitialized())
        {
            return "Runtime: stopped\nPlatform: Android\nRenderer: not available yet";
        }

        return std::string("Runtime: initialized\n")
            + "Platform: " + Surreal::Engine::GetPlatformName() + "\n"
            + "Core: Surreal C++20\n"
            + "Events: ready\n"
            + "Modules: ready\n"
            + "Renderer: pending Vulkan integration";
    }
}

extern "C"
JNIEXPORT jboolean JNICALL
Java_com_surrealengine_sandbox_MainActivity_nativeStart(
    JNIEnv*, jobject)
{
    if (g_engine && g_engine->IsInitialized())
    {
        return JNI_TRUE;
    }

    g_engine = std::make_unique<Surreal::Engine>();
    if (!g_engine->Initialize({"Surreal Android Sandbox"}))
    {
        g_status = "Engine initialization failed.";
        g_engine.reset();
        return JNI_FALSE;
    }

    g_status = BuildStatus();
    return JNI_TRUE;
}

extern "C"
JNIEXPORT jstring JNICALL
Java_com_surrealengine_sandbox_MainActivity_nativeGetStatus(
    JNIEnv* env, jobject)
{
    g_status = BuildStatus();
    return env->NewStringUTF(g_status.c_str());
}

extern "C"
JNIEXPORT jboolean JNICALL
Java_com_surrealengine_sandbox_MainActivity_nativeRunCoreCheck(
    JNIEnv*, jobject)
{
    if (!g_engine || !g_engine->IsInitialized())
    {
        return JNI_FALSE;
    }

    int received = 0;
    const auto listener = g_engine->GetEvents().Subscribe<CoreCheckEvent>(
        [&received](const CoreCheckEvent& event)
        {
            received = event.value;
        });

    g_engine->GetEvents().Publish(CoreCheckEvent{42});
    g_engine->GetEvents().Unsubscribe(listener);

    return received == 42 ? JNI_TRUE : JNI_FALSE;
}

extern "C"
JNIEXPORT void JNICALL
Java_com_surrealengine_sandbox_MainActivity_nativeStop(
    JNIEnv*, jobject)
{
    if (g_engine)
    {
        g_engine->Shutdown();
        g_engine.reset();
    }
    g_status = "Runtime: stopped";
}
