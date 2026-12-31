// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#pragma once

#include <cstdint>
#include <span>

namespace MCPP::Bedrock::Server::Hooks
{
    class CodeMemory
    {
    public:
        static std::uintptr_t AllocateBelow(std::uintptr_t address, std::span<const std::uint8_t> code);
        static bool Write(std::uintptr_t address, std::span<const std::uint8_t> code);
    };
}