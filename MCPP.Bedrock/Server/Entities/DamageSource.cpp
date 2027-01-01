// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Server/Entities/DamageSource.hpp"

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <string_view>

#include "MCPP.API/Bridge/Handle.hpp"
#include "MCPP.Bedrock/Server/Versions/ServerLayout.hpp"

namespace MCPP::Bedrock::Server::Entities
{
    namespace
    {
        constexpr std::array<std::string_view, 35> Causes{
            "override", "contact", "entityAttack", "projectile", "suffocation", "fall", "fire", "fireTick", "lava",
            "drowning", "blockExplosion", "entityExplosion", "void", "selfDestruct", "magic", "wither", "starve",
            "anvil", "thorns", "fallingBlock", "piston", "flyIntoWall", "magma", "fireworks", "lightning",
            "charging", "temperature", "freezing", "stalactite", "stalagmite", "ramAttack", "sonicBoom", "campfire",
            "soulCampfire", "maceSmash"
        };

        API::Bridge::Handle ReadID(std::uintptr_t source, std::size_t functionOffset, std::size_t offset)
        {
            const auto functions = *std::bit_cast<const std::uintptr_t*>(source);
            const auto hasID = *std::bit_cast<bool (* const*)(std::uintptr_t)>(functions + functionOffset);

            return hasID(source) ? *std::bit_cast<const API::Bridge::Handle*>(source + offset) : API::Bridge::Handle{};
        }
    }

    DamageSource::DamageSource(std::uintptr_t address) : m_address(address)
    {
    }

    std::string_view DamageSource::GetCause() const
    {
        const auto cause = *std::bit_cast<const std::uint32_t*>(
            m_address + Versions::ServerLayout::DamageCauseOffset
        );

        return cause < Causes.size() ? Causes[cause] : "none";
    }

    API::Bridge::Handle DamageSource::GetDamagingEntityID() const
    {
        using Versions::ServerLayout;

        return ReadID(m_address, ServerLayout::HasDamagingEntityFunctionOffset, ServerLayout::DamagingEntityOffset);
    }

    API::Bridge::Handle DamageSource::GetDamagingProjectileID() const
    {
        using Versions::ServerLayout;

        return ReadID(
            m_address, ServerLayout::HasDamagingProjectileFunctionOffset, ServerLayout::DamagingProjectileOffset
        );
    }
}