// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#pragma once

#include <cstdint>
#include <optional>
#include <string_view>

#include "MCPP.API/Bridge/Handle.hpp"
#include "MCPP.Bedrock/Server/Entities/Entity.hpp"
#include "MCPP.Bedrock/Server/Hooks/ServerFunction.hpp"

namespace MCPP::Bedrock::Server::Worlds
{
    class World
    {
    public:
        explicit World(std::uintptr_t address);

        static Hooks::ServerFunction GetFindEntityFunction();

        std::string_view GetDimensionID(std::int32_t dimension) const;
        std::optional<Entities::Entity> FindEntity(API::Bridge::Handle entityID) const;

    private:
        std::uintptr_t m_address = 0;
    };
}