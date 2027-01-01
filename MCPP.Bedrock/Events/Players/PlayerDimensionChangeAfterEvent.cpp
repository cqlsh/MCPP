// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Events/Players/PlayerDimensionChangeAfterEvent.hpp"

#include <bit>
#include <cstdint>
#include <format>
#include <optional>
#include <string>

#include "MCPP.API/Logging/Logger.hpp"
#include "MCPP.Bedrock/Server/Entities/Player.hpp"
#include "MCPP.Bedrock/Server/Versions/ServerLayout.hpp"
#include "MCPP.Bedrock/Server/Worlds/World.hpp"

namespace MCPP::Bedrock::Events::Players
{
    namespace
    {
        constexpr float UnknownHeight = 32767.0F;
    }

    void PlayerDimensionChangeAfterEvent::Report(std::uintptr_t message)
    {
        using Server::Entities::Player;
        using Server::Versions::ServerLayout;

        const std::optional<Player> player = Player::Find(message);

        if (player.has_value())
        {
            const Server::Worlds::World world = player->GetWorld();
            const auto fromDimension = *std::bit_cast<const std::int32_t*>(
                message + ServerLayout::FromDimensionOffset
            );
            const auto toDimension = *std::bit_cast<const std::int32_t*>(message + ServerLayout::ToDimensionOffset);
            const auto [fromX, fromY, fromZ] = Player::ReadLocation(message + ServerLayout::FromLocationOffset);
            const auto [x, y, z] = player->GetLocation();

            std::string text = std::format(
                "{} with the ID {} moved from {} at {:.2f} {:.2f} {:.2f} to {}", player->GetName(),
                std::bit_cast<std::int64_t>(player->GetID().value), world.GetDimensionID(fromDimension), fromX, fromY,
                fromZ, world.GetDimensionID(toDimension)
            );

            if (y < UnknownHeight)
            {
                text += std::format(" at {:.2f} {:.2f} {:.2f}", x, y, z);
            }

            API::Logging::Logger::Info(text + ".");
        }
    }
}