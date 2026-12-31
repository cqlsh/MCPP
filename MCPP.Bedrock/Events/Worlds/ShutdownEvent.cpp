// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Events/Worlds/ShutdownEvent.hpp"

#include <cstdint>
#include <cstdio>
#include <tuple>

#include "MCPP.Bedrock/Server/Hooks/Hook.hpp"
#include "MCPP.Bedrock/Server/Versions/ServerLayout.hpp"

namespace MCPP::Bedrock::Events::Worlds
{
    namespace
    {
        std::uintptr_t (*original)(std::uintptr_t) = nullptr;

        std::uintptr_t OnShutdown(std::uintptr_t world)
        {
            std::ignore = std::fputs("The world is shutting down.\n", stdout);
            std::ignore = std::fflush(stdout);

            return original(world);
        }
    }

    Server::Hooks::Hook ShutdownEvent::GetHook()
    {
        return {Server::Versions::ServerLayout::ShutdownFunction, &OnShutdown, &original};
    }
}