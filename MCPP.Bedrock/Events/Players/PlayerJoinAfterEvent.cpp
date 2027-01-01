// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Events/Players/PlayerJoinAfterEvent.hpp"

#include <bit>
#include <cstdint>
#include <format>

#include "MCPP.API/Logging/Logger.hpp"
#include "MCPP.Bedrock/Server/Entities/Player.hpp"
#include "MCPP.Bedrock/Server/Hooks/Hook.hpp"
#include "MCPP.Bedrock/Server/Versions/ServerLayout.hpp"

namespace MCPP::Bedrock::Events::Players
{
    namespace
    {
        std::uintptr_t (*original)(std::uintptr_t, std::uintptr_t, std::uintptr_t) = nullptr;

        std::uintptr_t OnPlayerJoin(std::uintptr_t network, std::uintptr_t player, std::uintptr_t networkID)
        {
            const std::uintptr_t result = original(network, player, networkID);

            const Server::Entities::Player joined{player};

            API::Logging::Logger::Info(
                std::format(
                    "{} joined with the ID {}.", joined.GetName(), std::bit_cast<std::int64_t>(joined.GetID().value)
                )
            );

            return result;
        }
    }

    Server::Hooks::Hook PlayerJoinAfterEvent::GetHook()
    {
        return {Server::Versions::ServerLayout::PlayerJoinFunction, &OnPlayerJoin, &original};
    }
}