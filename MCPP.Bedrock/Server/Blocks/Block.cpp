// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Server/Blocks/Block.hpp"

#include <bit>
#include <cstdint>
#include <string_view>

#include "MCPP.Bedrock/Server/Strings/ServerString.hpp"
#include "MCPP.Bedrock/Server/Versions/ServerLayout.hpp"

namespace MCPP::Bedrock::Server::Blocks
{
    Block::Block(std::uintptr_t address) : m_address(address)
    {
    }

    std::string_view Block::GetTypeID() const
    {
        using Versions::ServerLayout;

        const auto type = *std::bit_cast<const std::uintptr_t*>(m_address + ServerLayout::BlockTypeOffset);

        return Strings::ServerString::Read(type + ServerLayout::BlockTypeIDOffset);
    }
}