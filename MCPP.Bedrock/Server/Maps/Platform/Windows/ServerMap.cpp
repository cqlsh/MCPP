// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Server/Maps/ServerMap.hpp"

#include <bit>
#include <cstddef>
#include <cstdint>

namespace MCPP::Bedrock::Server::Maps
{
    namespace
    {
        constexpr std::size_t EndNodeOffset = 0x08;
        constexpr std::size_t KeyOffset = 0x10;
        constexpr std::size_t ValueOffset = 0x18;
    }

    std::uintptr_t ServerMap::Find(std::uintptr_t map, std::int32_t key)
    {
        const auto end = *std::bit_cast<const std::uintptr_t*>(map + EndNodeOffset);
        auto node = *std::bit_cast<const std::uintptr_t*>(end);

        while (node != end && *std::bit_cast<const std::uint16_t*>(node + KeyOffset) != key)
        {
            node = *std::bit_cast<const std::uintptr_t*>(node);
        }

        return node == end ? 0 : node + ValueOffset;
    }
}