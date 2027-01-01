// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Events/Entities/EntityDieAfterEvent.hpp"

#include <bit>
#include <cstdint>
#include <format>
#include <optional>
#include <string>
#include <string_view>

#include "MCPP.API/Logging/Logger.hpp"
#include "MCPP.Bedrock/Server/Entities/DamageSource.hpp"
#include "MCPP.Bedrock/Server/Entities/Entity.hpp"
#include "MCPP.Bedrock/Server/Entities/Player.hpp"
#include "MCPP.Bedrock/Server/Hooks/Hook.hpp"
#include "MCPP.Bedrock/Server/Versions/ServerLayout.hpp"
#include "MCPP.Bedrock/Server/Worlds/World.hpp"

namespace MCPP::Bedrock::Events::Entities
{
    namespace
    {
        constexpr std::uint8_t DieKind = 6;

        std::uintptr_t (*original)(std::uintptr_t, std::uintptr_t) = nullptr;

        std::string GetName(const Server::Entities::Entity& entity)
        {
            const std::string_view type = entity.GetTypeID();

            if (type == "minecraft:player")
            {
                return std::string{Server::Entities::Player{entity.GetAddress()}.GetName()};
            }

            const std::string_view nameTag = entity.GetNameTag();

            return nameTag.empty() ? std::string{type} : std::format("{} ({})", nameTag, type);
        }

        void Report(const Server::Entities::Player& player, const Server::Entities::DamageSource& source)
        {
            using Server::Entities::Entity;

            const Server::Worlds::World world = player.GetWorld();
            const std::optional<Entity> entity = world.FindEntity(source.GetDamagingEntityID());
            const std::optional<Entity> projectile = world.FindEntity(source.GetDamagingProjectileID());
            const auto [x, y, z] = player.GetLocation();

            std::string text = std::format(
                "{} with the ID {} died in {} at {:.2f} {:.2f} {:.2f} from {}", player.GetName(),
                std::bit_cast<std::int64_t>(player.GetID().value), player.GetDimensionID(), x, y, z, source.GetCause()
            );

            if (entity.has_value())
            {
                text += std::format(
                    " by {} with the ID {}", GetName(*entity), std::bit_cast<std::int64_t>(entity->GetID().value)
                );
            }

            if (projectile.has_value())
            {
                text += std::format(" using {}", projectile->GetTypeID());
            }

            API::Logging::Logger::Info(text + ".");
        }

        std::uintptr_t OnEntityAfterEvent(std::uintptr_t coordinator, std::uintptr_t event)
        {
            using Server::Entities::Player;
            using Server::Versions::ServerLayout;

            const std::uintptr_t result = original(coordinator, event);

            if (*std::bit_cast<const std::uint8_t*>(event + ServerLayout::EntityAfterEventKindOffset) == DieKind)
            {
                const std::uintptr_t message = *std::bit_cast<const std::uintptr_t*>(event);
                const std::optional<Player> player = Player::Find(message);

                if (player.has_value())
                {
                    const auto source = *std::bit_cast<const std::uintptr_t*>(
                        message + ServerLayout::DamageSourceOffset
                    );

                    Report(*player, Server::Entities::DamageSource{source});
                }
            }

            return result;
        }
    }

    Server::Hooks::Hook EntityDieAfterEvent::GetHook()
    {
        return {Server::Versions::ServerLayout::EntityAfterEventFunction, &OnEntityAfterEvent, &original};
    }
}