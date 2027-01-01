// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Events/Worlds/TickEvent.hpp"

#include <cstdint>

#include "MCPP.Bedrock/Server/Console/StopSignal.hpp"
#include "MCPP.Bedrock/Server/Hooks/Hook.hpp"
#include "MCPP.Bedrock/Server/Hooks/ServerFunction.hpp"
#include "MCPP.Bedrock/Server/Versions/ServerLayout.hpp"

namespace MCPP::Bedrock::Events::Worlds
{
    namespace
    {
        std::uintptr_t (*original)(std::uintptr_t world) = nullptr;
        void (*stop)() = nullptr;

        std::uintptr_t OnTick(std::uintptr_t world)
        {
            if (Server::Console::StopSignal::Take())
            {
                stop();
            }

            return original(world);
        }
    }

    Server::Hooks::Hook TickEvent::GetHook()
    {
        return {Server::Versions::ServerLayout::TickFunction, &OnTick, &original};
    }

    Server::Hooks::ServerFunction TickEvent::GetStopFunction()
    {
        return {Server::Versions::ServerLayout::StopFunction, &stop};
    }
}