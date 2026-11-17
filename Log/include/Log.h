#pragma once
#ifdef LOG_BUILD_DLL
#define LOG_API __declspec(dllexport)
#else
#define LOG_API __declspec(dllimport)
#endif

#include <memory>
#include <Engine4/Engine.h>
#include "spdlog/spdlog.h"

namespace engine4
{
    class LOG_API Log
    {
    public:
        static void Init();

        inline static std::shared_ptr<spdlog::logger>& GetEngineLogger() { return s_EngineLogger; }
        inline static std::shared_ptr<spdlog::logger>& GetGameLogger() { return s_GameLogger; }

    private:
        static std::shared_ptr<spdlog::logger> s_EngineLogger;
        static std::shared_ptr<spdlog::logger> s_GameLogger;
    };
}

// Logging Macros for Engine
#define LOG_ENGINE_TRACE(...)    ::engine4::Log::GetEngineLogger()->trace(__VA_ARGS__)
#define LOG_ENGINE_INFO(...)     ::engine4::Log::GetEngineLogger()->info(__VA_ARGS__)
#define LOG_ENGINE_WARN(...)     ::engine4::Log::GetEngineLogger()->warn(__VA_ARGS__)
#define LOG_ENGINE_ERROR(...)    ::engine4::Log::GetEngineLogger()->error(__VA_ARGS__)
#define LOG_ENGINE_FATAL(...)    ::engine4::Log::GetEngineLogger()->fatal(__VA_ARGS__)

// Logging Macros for Game
#define LOG_TRACE(...)           ::engine4::Log::GetGameLogger()->trace(__VA_ARGS__)
#define LOG_INFO(...)            ::engine4::Log::GetGameLogger()->info(__VA_ARGS__)
#define LOG_WARN(...)            ::engine4::Log::GetGameLogger()->warn(__VA_ARGS__)
#define LOG_ERROR(...)           ::engine4::Log::GetGameLogger()->error(__VA_ARGS__)
#define LOG_FATAL(...)           ::engine4::Log::GetGameLogger()->fatal(__VA_ARGS__)

