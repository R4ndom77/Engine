#include "Engine/Log.h"

#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_color_sinks.h>

namespace Engine {

static std::shared_ptr<spdlog::logger> s_CoreLogger;
static std::shared_ptr<spdlog::logger> s_RuntimeLogger;
static std::shared_ptr<spdlog::logger> s_ClientLogger;

void Log::Init() {
    spdlog::set_pattern("%^[%H:%M:%S][%n][%l]: %v%$");
    s_CoreLogger = spdlog::stdout_color_mt("ENGINE");
    s_CoreLogger->set_level(spdlog::level::trace);

    s_RuntimeLogger = spdlog::stdout_color_mt("RUNTIME");
    s_RuntimeLogger->set_level(spdlog::level::trace);

    s_ClientLogger = spdlog::stdout_color_mt("CLIENT");
    s_ClientLogger->set_level(spdlog::level::trace);

    ENGINE_INFO("Logger initialized!");
}

void Log::Shutdown() {
    ENGINE_INFO("Shutting down Logger!");
    spdlog::shutdown();
}

void Log::EngineWrite(Level level, std::string_view message) {
    switch (level) {
        case Level::Trace:
            s_CoreLogger->trace(message);
            break;
        case Level::Debug:
            s_CoreLogger->debug(message);
            break;
        case Level::Info:
            s_CoreLogger->info(message);
            break;
        case Level::Warn:
            s_CoreLogger->warn(message);
            break;
        case Level::Error:
            s_CoreLogger->error(message);
            break;
        case Level::Critical:
            s_CoreLogger->critical(message);
            break;
    }
}

void Log::RuntimeWrite(Level level, std::string_view message) {
    switch (level) {
        case Level::Trace:
            s_RuntimeLogger->trace(message);
            break;
        case Level::Debug:
            s_RuntimeLogger->debug(message);
            break;
        case Level::Info:
            s_RuntimeLogger->info(message);
            break;
        case Level::Warn:
            s_RuntimeLogger->warn(message);
            break;
        case Level::Error:
            s_RuntimeLogger->error(message);
            break;
        case Level::Critical:
            s_RuntimeLogger->critical(message);
            break;
    }
}

void Log::ClientWrite(Level level, std::string_view message) {
    switch (level) {
        case Level::Trace:
            s_ClientLogger->trace(message);
            break;
        case Level::Debug:
            s_ClientLogger->debug(message);
            break;
        case Level::Info:
            s_ClientLogger->info(message);
            break;
        case Level::Warn:
            s_ClientLogger->warn(message);
            break;
        case Level::Error:
            s_ClientLogger->error(message);
            break;
        case Level::Critical:
            s_ClientLogger->critical(message);
            break;
    }
}

}
