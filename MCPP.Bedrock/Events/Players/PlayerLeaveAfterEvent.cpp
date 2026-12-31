// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Events/Players/PlayerLeaveAfterEvent.hpp"

#include <bit>
#include <cinttypes>
#include <cstdint>
#include <cstdio>
#include <string>
#include <tuple>

#include "MCPP.API/Bridge/Handle.hpp"
#include "MCPP.Bedrock/Server/Entities/Player.hpp"
#include "MCPP.Bedrock/Server/Hooks/Hook.hpp"
#include "MCPP.Bedrock/Server/Versions/ServerLayout.hpp"

namespace MCPP::Bedrock::Events::Players
{
    namespace
    {
        std::uintptr_t (*original)(std::uintptr_t, std::uintptr_t, std::uintptr_t) = nullptr;

        std::uintptr_t OnPlayerLeave(std::uintptr_t network, std::uintptr_t player, std::uintptr_t isSilent)
        {
            const Server::Entities::Player leaving{player};
            const API::Bridge::Handle playerID = leaving.GetID();
            const std::string playerName{leaving.GetName()};

            const std::uintptr_t result = original(network, player, isSilent);

            std::ignore = std::printf(
                "%s left with the ID %" PRId64 ".\n", playerName.c_str(), std::bit_cast<std::int64_t>(playerID.value)
            );
            std::ignore = std::fflush(stdout);

            return result;
        }
    }

    Server::Hooks::Hook PlayerLeaveAfterEvent::GetHook()
    {
        return {Server::Versions::ServerLayout::PlayerLeaveFunction, &OnPlayerLeave, &original};
    }
}