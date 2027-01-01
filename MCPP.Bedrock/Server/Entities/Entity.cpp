// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Server/Entities/Entity.hpp"

#include <bit>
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
        const std::uint64_t* (*findID)(std::uintptr_t entity) = nullptr;
        std::uintptr_t (*findNameTag)(std::uintptr_t entity) = nullptr;
    }

    Entity::Entity(std::uintptr_t address) : m_address(address)
    {
    }

    Hooks::ServerFunction Entity::GetIDFunction()
    {
        return {Versions::ServerLayout::EntityIDFunction, &findID};
    }

    Hooks::ServerFunction Entity::GetNameTagFunction()
    {
        return {Versions::ServerLayout::EntityNameTagFunction, &findNameTag};
    }

    std::uintptr_t Entity::GetAddress() const
    {
        return m_address;
    }

    API::Bridge::Handle Entity::GetID() const
    {
        return {*findID(m_address)};
    }

    std::string_view Entity::GetTypeID() const
    {
        using Versions::ServerLayout;

        const auto definition = *std::bit_cast<const std::uintptr_t*>(
            m_address + ServerLayout::EntityDefinitionOffset
        );

        return Strings::ServerString::Read(definition + ServerLayout::EntityTypeIDOffset);
    }

    std::string_view Entity::GetNameTag() const
    {
        return Strings::ServerString::Read(findNameTag(m_address));
    }
}