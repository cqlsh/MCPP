// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Server/Versions/ServerVersion.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <span>

#include <elf.h>
#include <link.h>

namespace MCPP::Bedrock::Server::Versions
{
    namespace
    {
        constexpr std::array<std::uint8_t, 20> BuildID{
            0xB9, 0xAA, 0x49, 0xA6, 0x23, 0x8D, 0x13, 0x96, 0xC7, 0x0A,
            0xB0, 0x46, 0x46, 0x9C, 0xBF, 0x3A, 0xAF, 0x11, 0xDE, 0x55
        };

        int ReadProgram(dl_phdr_info* program, std::size_t /*size*/, void* result)
        {
            for (const ElfW(Phdr)& segment : std::span{program->dlpi_phdr, program->dlpi_phnum})
            {
                if (segment.p_type == PT_NOTE)
                {
                    const auto* const start = std::bit_cast<const std::uint8_t*>(program->dlpi_addr + segment.p_vaddr);
                    const std::span notes{start, segment.p_memsz};
                    *static_cast<bool*>(result) |= std::ranges::contains_subrange(notes, BuildID);
                }
            }

            return 1;
        }
    }

    bool ServerVersion::IsSupported()
    {
        bool isSupported = false;
        dl_iterate_phdr(ReadProgram, &isSupported);

        return isSupported;
    }
}