// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#pragma once

#include <cstdint>
#include <string_view>

namespace MCPP::Bedrock::Server::Blocks
{
    class Block
    {
    public:
        explicit Block(std::uintptr_t address);

        std::string_view GetTypeID() const;

    private:
        std::uintptr_t m_address = 0;
    };
}