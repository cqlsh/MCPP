// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#pragma once

#include <cstdint>
#include <span>

namespace MCPP::Bedrock::Server::Scanning
{
    class ServerCode
    {
    public:
        static std::span<const std::uint8_t> Get();
    };
}