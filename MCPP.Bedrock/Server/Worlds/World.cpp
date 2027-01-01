// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Server/Worlds/World.hpp"

#include <bit>
#include <cstddef>
#include <cstdint>
#include <string_view>

#include "MCPP.Bedrock/Server/Maps/ServerMap.hpp"
#include "MCPP.Bedrock/Server/Strings/ServerString.hpp"
#include "MCPP.Bedrock/Server/Versions/ServerLayout.hpp"

namespace MCPP::Bedrock::Server::Worlds
{
    World::World(std::uintptr_t address) : m_address(address)
    {
    }

    std::string_view World::GetDimensionID(std::int32_t dimension) const
    {
        using Versions::ServerLayout;

        std::uintptr_t storage = m_address;

        for (const std::size_t offset : {
                 ServerLayout::WorldDimensionsOffset, ServerLayout::DimensionManagerOffset,
                 ServerLayout::DimensionStorageOffset
             })
        {
            storage = *std::bit_cast<const std::uintptr_t*>(storage + offset);
        }

        const std::uintptr_t entry = Maps::ServerMap::Find(storage + ServerLayout::DimensionMapOffset, dimension);

        if (entry == 0)
        {
            return {};
        }

        return Strings::ServerString::Read(
            *std::bit_cast<const std::uintptr_t*>(entry) + ServerLayout::DimensionIDOffset
        );
    }
}