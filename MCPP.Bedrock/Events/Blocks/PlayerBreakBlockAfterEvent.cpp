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
#include "MCPP.Bedrock/Server/Versions/ServerLayout.hpp"

namespace MCPP::Bedrock::Events::Blocks
{
    void PlayerBreakBlockAfterEvent::Report(std::uintptr_t message)
    {
        using Server::Blocks::Block;
        using Server::Entities::Player;
        using Server::Versions::ServerLayout;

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
    }
}