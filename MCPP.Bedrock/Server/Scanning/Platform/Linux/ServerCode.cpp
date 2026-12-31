// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Server/Scanning/ServerCode.hpp"

#include <bit>
#include <cstddef>
#include <cstdint>
#include <span>

#include <elf.h>
#include <link.h>

namespace MCPP::Bedrock::Server::Scanning
{
    namespace
    {
        int ReadProgram(dl_phdr_info* program, std::size_t /*size*/, void* result)
        {
            for (const ElfW(Phdr)& segment : std::span{program->dlpi_phdr, program->dlpi_phnum})
            {
                if (segment.p_type == PT_LOAD && (segment.p_flags & PF_X) != 0)
                {
                    const auto* const start = std::bit_cast<const std::uint8_t*>(program->dlpi_addr + segment.p_vaddr);
                    *static_cast<std::span<const std::uint8_t>*>(result) = {start, segment.p_memsz};
                    break;
                }
            }

            return 1;
        }
    }

    std::span<const std::uint8_t> ServerCode::Get()
    {
        std::span<const std::uint8_t> code;
        dl_iterate_phdr(ReadProgram, &code);

        return code;
    }
}