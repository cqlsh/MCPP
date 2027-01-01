// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#pragma once

#include <array>
#include <cstdint>
#include <optional>
#include <string_view>

#include "MCPP.API/Bridge/Handle.hpp"
#include "MCPP.Bedrock/Server/Hooks/ServerFunction.hpp"
#include "MCPP.Bedrock/Server/Worlds/World.hpp"

namespace MCPP::Bedrock::Server::Entities
{
    class Player
    {
    public:
        explicit Player(std::uintptr_t address);

        static Hooks::ServerFunction GetIDFunction();
        static Hooks::ServerFunction GetFindFunction();

        static std::optional<Player> Find(std::uintptr_t reference);
        static std::array<float, 3> ReadLocation(std::uintptr_t address);

        API::Bridge::Handle GetID() const;
        std::string_view GetName() const;
        std::array<float, 3> GetLocation() const;
        Worlds::World GetWorld() const;

    private:
        std::uintptr_t m_address = 0;
    };
}