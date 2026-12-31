// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Server/Scanning/ServerCode.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <span>

#include <Windows.h>

namespace MCPP::Bedrock::Server::Scanning
{
    namespace
    {
        template <typename THeader>
        THeader Read(const std::uint8_t* address)
        {
            THeader header{};
            std::memcpy(&header, address, sizeof(header));

            return header;
        }
    }

    std::span<const std::uint8_t> ServerCode::Get()
    {
        const void* const module = GetModuleHandleW(nullptr);
        const auto* const base = static_cast<const std::uint8_t*>(module);
        const std::uint8_t* const headers = base + Read<IMAGE_DOS_HEADER>(base).e_lfanew;
        const auto file = Read<IMAGE_NT_HEADERS>(headers).FileHeader;
        const std::uint8_t* section = headers + offsetof(IMAGE_NT_HEADERS, OptionalHeader) + file.SizeOfOptionalHeader;

        for (WORD index = 0; index < file.NumberOfSections; ++index)
        {
            const auto header = Read<IMAGE_SECTION_HEADER>(section);

            if ((header.Characteristics & IMAGE_SCN_MEM_EXECUTE) != 0)
            {
                return {base + header.VirtualAddress, header.Misc.VirtualSize};
            }

            section += sizeof(IMAGE_SECTION_HEADER);
        }

        return {};
    }
}