// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#pragma once

#include <cstdint>
#include <string_view>

namespace MCPP::Bedrock::Server::Strings
{
    class ServerString
    {
    public:
        static std::string_view Read(std::uintptr_t address);
    };
}