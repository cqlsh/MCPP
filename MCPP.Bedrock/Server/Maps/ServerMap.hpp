// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#pragma once

#include <cstdint>

namespace MCPP::Bedrock::Server::Maps
{
    class ServerMap
    {
    public:
        static std::uintptr_t Find(std::uintptr_t map, std::int32_t key);
    };
}