// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Server/Hooks/CodeMemory.hpp"

#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <span>

#include <sys/mman.h>

namespace MCPP::Bedrock::Server::Hooks
{
    namespace
    {
        constexpr std::size_t PageSize = 4096;
        constexpr std::uintptr_t Step = 0x10000;
        constexpr std::uintptr_t Reach = 0x40000000;
    }

    std::uintptr_t CodeMemory::AllocateBelow(std::uintptr_t address, std::span<const std::uint8_t> code)
    {
        constexpr int Flags = MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE;
        const std::uintptr_t start = address - address % Step;

        for (std::uintptr_t place = start - Step; place > start - Reach; place -= Step)
        {
            void* const memory = std::bit_cast<void*>(place);

            if (mmap(memory, code.size(), PROT_READ | PROT_EXEC, Flags, -1, 0) == memory)
            {
                return Write(place, code) ? place : 0;
            }
        }

        return 0;
    }

    bool CodeMemory::Write(std::uintptr_t address, std::span<const std::uint8_t> code)
    {
        const std::size_t offset = address % PageSize;
        const std::size_t size = offset + code.size();
        void* const page = std::bit_cast<void*>(address - offset);

        if (mprotect(page, size, PROT_READ | PROT_WRITE) != 0)
        {
            return false;
        }

        std::memcpy(std::bit_cast<void*>(address), code.data(), code.size());

        return mprotect(page, size, PROT_READ | PROT_EXEC) == 0;
    }
}