// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Events/Players/PlayerSpawnAfterEvent.hpp"

#include <bit>
#include <cstdint>
#include <format>
#include <optional>

#include "MCPP.API/Logging/Logger.hpp"
#include "MCPP.Bedrock/Server/Entities/Player.hpp"

namespace MCPP::Bedrock::Events::Players
{
    void PlayerSpawnAfterEvent::Report(std::uintptr_t message, bool isInitialSpawn)
    {
        const std::optional<Server::Entities::Player> player = Server::Entities::Player::Find(message);

        if (player.has_value())
        {
            API::Logging::Logger::Info(
                std::format(
                    "{} {} with the ID {}.", player->GetName(), isInitialSpawn ? "spawned" : "respawned",
                    std::bit_cast<std::int64_t>(player->GetID().value)
                )
            );
        }
    }
}