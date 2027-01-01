// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Events/Blocks/PlayerBreakBlockAfterEvent.hpp"

#include <array>
#include <bit>
#include <cstdint>
#include <format>
#include <optional>

#include "MCPP.API/Logging/Logger.hpp"
#include "MCPP.Bedrock/Server/Blocks/Block.hpp"
#include "MCPP.Bedrock/Server/Entities/Player.hpp"
#include "MCPP.Bedrock/Server/Hooks/Hook.hpp"
#include "MCPP.Bedrock/Server/Versions/ServerLayout.hpp"

namespace MCPP::Bedrock::Events::Blocks
{
    namespace
    {
        constexpr std::uint8_t BreakBlockKind = 6;

        std::uintptr_t (*original)(std::uintptr_t, std::uintptr_t, std::uintptr_t) = nullptr;

        std::uintptr_t OnPlayerAfterEvent(std::uintptr_t coordinator, std::uintptr_t handler, std::uintptr_t event)
        {
            using Server::Blocks::Block;
            using Server::Entities::Player;
            using Server::Versions::ServerLayout;

            const std::uintptr_t result = original(coordinator, handler, event);

            if (*std::bit_cast<const std::uint8_t*>(event + ServerLayout::PlayerAfterEventKindOffset) != BreakBlockKind)
            {
                return result;
            }

            const std::uintptr_t message = *std::bit_cast<const std::uintptr_t*>(event);
            const std::optional<Player> player = Player::Find(message);

            if (player.has_value())
            {
                const Block block{*std::bit_cast<const std::uintptr_t*>(message + ServerLayout::BrokenBlockOffset)};
                const auto [x, y, z] = *std::bit_cast<const std::array<std::int32_t, 3>*>(
                    message + ServerLayout::BrokenBlockLocationOffset
                );

                API::Logging::Logger::Info(
                    std::format(
                        "{} with the ID {} broke {} at {} {} {}.", player->GetName(),
                        std::bit_cast<std::int64_t>(player->GetID().value), block.GetTypeID(), x, y, z
                    )
                );
            }

            return result;
        }
    }

    Server::Hooks::Hook PlayerBreakBlockAfterEvent::GetHook()
    {
        return {Server::Versions::ServerLayout::PlayerAfterEventFunction, &OnPlayerAfterEvent, &original};
    }
}