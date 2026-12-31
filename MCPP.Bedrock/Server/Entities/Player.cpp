// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Server/Entities/Player.hpp"

#include <cstdint>
#include <string_view>

#include "MCPP.API/Bridge/Handle.hpp"
#include "MCPP.Bedrock/Server/Hooks/ServerFunction.hpp"
#include "MCPP.Bedrock/Server/Strings/ServerString.hpp"
#include "MCPP.Bedrock/Server/Versions/ServerLayout.hpp"

namespace MCPP::Bedrock::Server::Entities
{
    namespace
    {
        const std::uint64_t* (*findID)(std::uintptr_t player) = nullptr;
    }

    Player::Player(std::uintptr_t address) : m_address(address)
    {
    }

    Hooks::ServerFunction Player::GetIDFunction()
    {
        return {Versions::ServerLayout::PlayerIDFunction, &findID};
    }

    API::Bridge::Handle Player::GetID() const
    {
        return {*findID(m_address)};
    }

    std::string_view Player::GetName() const
    {
        return Strings::ServerString::Read(m_address + Versions::ServerLayout::PlayerNameOffset);
    }
}