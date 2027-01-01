// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#pragma once

#include <array>
#include <cstdint>
#include <optional>
#include <string_view>

#include "MCPP.Bedrock/Server/Entities/Entity.hpp"
#include "MCPP.Bedrock/Server/Hooks/ServerFunction.hpp"
#include "MCPP.Bedrock/Server/Worlds/World.hpp"

namespace MCPP::Bedrock::Server::Entities
{
    class Player : public Entity
    {
    public:
        using Entity::Entity;

        static Hooks::ServerFunction GetFindFunction();

        static std::optional<Player> Find(std::uintptr_t reference);
        static std::array<float, 3> ReadLocation(std::uintptr_t address);

        std::string_view GetName() const;
        std::array<float, 3> GetLocation() const;
        std::string_view GetDimensionID() const;
        Worlds::World GetWorld() const;
    };
}