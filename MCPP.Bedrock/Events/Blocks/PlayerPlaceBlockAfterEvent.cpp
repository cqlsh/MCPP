// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Events/Blocks/PlayerPlaceBlockAfterEvent.hpp"

#include <array>
#include <bit>
#include <cstdint>
#include <format>

#include "MCPP.API/Logging/Logger.hpp"
#include "MCPP.Bedrock/Server/Blocks/Block.hpp"
#include "MCPP.Bedrock/Server/Entities/Player.hpp"
#include "MCPP.Bedrock/Server/Hooks/Hook.hpp"
#include "MCPP.Bedrock/Server/Versions/ServerLayout.hpp"

namespace MCPP::Bedrock::Events::Blocks
{
    namespace
    {
        std::uintptr_t (*original)(
            std::uintptr_t, std::uintptr_t, std::uintptr_t, std::uintptr_t, std::uintptr_t
        ) = nullptr;

        std::uintptr_t OnPlayerPlaceBlock(
            std::uintptr_t listener, std::uintptr_t player, std::uintptr_t block, std::uintptr_t location,
            std::uintptr_t isUnderwater
        )
        {
            const std::uintptr_t result = original(listener, player, block, location, isUnderwater);

            const Server::Entities::Player placer{player};
            const Server::Blocks::Block placedBlock{block};
            const auto [x, y, z] = *std::bit_cast<const std::array<std::int32_t, 3>*>(location);

            API::Logging::Logger::Info(
                std::format(
                    "{} with the ID {} placed {} at {} {} {}.", placer.GetName(),
                    std::bit_cast<std::int64_t>(placer.GetID().value), placedBlock.GetTypeID(), x, y, z
                )
            );

            return result;
        }
    }

    Server::Hooks::Hook PlayerPlaceBlockAfterEvent::GetHook()
    {
        return {Server::Versions::ServerLayout::PlayerPlaceBlockFunction, &OnPlayerPlaceBlock, &original};
    }
}