// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Events/Worlds/ShutdownEvent.hpp"

#include <cstdint>

#include "MCPP.API/Logging/Logger.hpp"
#include "MCPP.Bedrock/Plugins/PluginManager.hpp"
#include "MCPP.Bedrock/Server/Hooks/Hook.hpp"
#include "MCPP.Bedrock/Server/Versions/ServerLayout.hpp"

namespace MCPP::Bedrock::Events::Worlds
{
    namespace
    {
        std::uintptr_t (*original)(std::uintptr_t) = nullptr;

        std::uintptr_t OnShutdown(std::uintptr_t world)
        {
            API::Logging::Logger::Info("The world is shutting down.");
            Plugins::PluginManager::DisableAll();

            return original(world);
        }
    }

    Server::Hooks::Hook ShutdownEvent::GetHook()
    {
        return {Server::Versions::ServerLayout::ShutdownFunction, &OnShutdown, &original};
    }
}