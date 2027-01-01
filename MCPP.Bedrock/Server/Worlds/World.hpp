// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#pragma once

#include <cstdint>
#include <string_view>

namespace MCPP::Bedrock::Server::Worlds
{
    class World
    {
    public:
        explicit World(std::uintptr_t address);

        std::string_view GetDimensionID(std::int32_t dimension) const;

    private:
        std::uintptr_t m_address = 0;
    };
}