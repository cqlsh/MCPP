// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Server/Hooks/CodeMemory.hpp"

#include <bit>
#include <cstdint>
#include <cstring>
#include <span>

#include <Windows.h>

namespace MCPP::Bedrock::Server::Hooks
{
    namespace
    {
        constexpr std::uintptr_t Step = 0x10000;
        constexpr std::uintptr_t Reach = 0x40000000;
    }

    std::uintptr_t CodeMemory::AllocateBelow(std::uintptr_t address, std::span<const std::uint8_t> code)
    {
        const std::uintptr_t start = address - address % Step;

        for (std::uintptr_t place = start - Step; place > start - Reach; place -= Step)
        {
            void* const memory = std::bit_cast<void*>(place);

            if (VirtualAlloc(memory, code.size(), MEM_RESERVE | MEM_COMMIT, PAGE_EXECUTE_READ) != nullptr)
            {
                return Write(place, code) ? place : 0;
            }
        }

        return 0;
    }

    bool CodeMemory::Write(std::uintptr_t address, std::span<const std::uint8_t> code)
    {
        void* const memory = std::bit_cast<void*>(address);
        DWORD protection = 0;

        if (VirtualProtect(memory, code.size(), PAGE_READWRITE, &protection) == FALSE)
        {
            return false;
        }

        std::memcpy(memory, code.data(), code.size());

        return VirtualProtect(memory, code.size(), protection, &protection) != FALSE &&
            FlushInstructionCache(GetCurrentProcess(), memory, code.size()) != FALSE;
    }
}