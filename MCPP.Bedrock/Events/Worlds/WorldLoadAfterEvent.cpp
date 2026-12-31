// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Events/Worlds/WorldLoadAfterEvent.hpp"

#include <cstdint>
#include <cstdio>
#include <tuple>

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

            std::ignore = std::fputs("The world is loaded.\n", stdout);
            std::ignore = std::fflush(stdout);

            return result;
        }
    }

    Server::Hooks::Hook WorldLoadAfterEvent::GetHook()
    {
        return {Server::Versions::ServerLayout::WorldLoadFunction, &OnWorldLoad, &original};
    }
}