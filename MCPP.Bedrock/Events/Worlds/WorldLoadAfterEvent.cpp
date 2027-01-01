// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Events/Worlds/WorldLoadAfterEvent.hpp"

#include <cstdint>

#include "MCPP.API/Logging/Logger.hpp"
#include "MCPP.Bedrock/Plugins/PluginManager.hpp"
#include "MCPP.Bedrock/Server/Console/StopSignal.hpp"
#include "MCPP.Bedrock/Server/Hooks/Hook.hpp"
#include "MCPP.Bedrock/Server/Versions/ServerLayout.hpp"

namespace MCPP::Bedrock::Events::Worlds
{
    namespace
    {
        std::uintptr_t (*original)(std::uintptr_t, std::uintptr_t) = nullptr;

        std::uintptr_t OnWorldLoad(std::uintptr_t scripts, std::uintptr_t server)
        {
            const std::uintptr_t result = original(scripts, server);

            API::Logging::Logger::Info("The world is loaded.");
            Server::Console::StopSignal::Catch();
            Plugins::PluginManager::EnableAll();

            return result;
        }
    }

    Server::Hooks::Hook WorldLoadAfterEvent::GetHook()
    {
        return {Server::Versions::ServerLayout::WorldLoadFunction, &OnWorldLoad, &original};
    }
}