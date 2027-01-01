// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Server/Entities/Player.hpp"

#include <array>
#include <bit>
#include <cstdint>
#include <cstring>
#include <optional>
#include <string_view>

#include "MCPP.API/Bridge/Handle.hpp"
#include "MCPP.Bedrock/Server/Hooks/ServerFunction.hpp"
#include "MCPP.Bedrock/Server/Strings/ServerString.hpp"
#include "MCPP.Bedrock/Server/Versions/ServerLayout.hpp"
#include "MCPP.Bedrock/Server/Worlds/World.hpp"

namespace MCPP::Bedrock::Server::Entities
{
    namespace
    {
        constexpr float EyeHeight = 1.62001F;

        struct EntityContext
        {
            std::uintptr_t registry = 0;
            std::uintptr_t entities = 0;
            std::uint32_t entity = 0;
        };

        const std::uint64_t* (*findID)(std::uintptr_t player) = nullptr;
        std::uintptr_t (*findPlayer)(const EntityContext* context, bool includesRemoved) = nullptr;
    }

    Player::Player(std::uintptr_t address) : m_address(address)
    {
    }

    Hooks::ServerFunction Player::GetIDFunction()
    {
        return {Versions::ServerLayout::PlayerIDFunction, &findID};
    }

    Hooks::ServerFunction Player::GetFindFunction()
    {
        return {Versions::ServerLayout::FindPlayerFunction, &findPlayer};
    }

    std::optional<Player> Player::Find(std::uintptr_t reference)
    {
        EntityContext context;
        std::memcpy(&context, std::bit_cast<const void*>(reference), sizeof(context));

        if (context.registry == 0)
        {
            return std::nullopt;
        }

        context.entities = context.registry + Versions::ServerLayout::RegistryEntitiesOffset;
        const std::uintptr_t player = findPlayer(&context, false);

        return player == 0 ? std::nullopt : std::optional{Player{player}};
    }

    std::array<float, 3> Player::ReadLocation(std::uintptr_t address)
    {
        const auto [x, y, z] = *std::bit_cast<const std::array<float, 3>*>(address);

        return {x, y - EyeHeight, z};
    }

    API::Bridge::Handle Player::GetID() const
    {
        return {*findID(m_address)};
    }

    std::string_view Player::GetName() const
    {
        return Strings::ServerString::Read(m_address + Versions::ServerLayout::PlayerNameOffset);
    }

    std::array<float, 3> Player::GetLocation() const
    {
        return ReadLocation(
            *std::bit_cast<const std::uintptr_t*>(m_address + Versions::ServerLayout::PlayerLocationOffset)
        );
    }

    Worlds::World Player::GetWorld() const
    {
        return Worlds::World{
            *std::bit_cast<const std::uintptr_t*>(m_address + Versions::ServerLayout::PlayerWorldOffset)
        };
    }
}