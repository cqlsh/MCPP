// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Server/Versions/ServerVersion.hpp"

#include <cstdint>
#include <cstring>

#include <Windows.h>

namespace MCPP::Bedrock::Server::Versions
{
    namespace
    {
        constexpr DWORD BuildTime = 0x6B1C5807;
    }

    bool ServerVersion::IsSupported()
    {
        const void* const module = GetModuleHandleW(nullptr);
        const auto* const base = static_cast<const std::uint8_t*>(module);

        IMAGE_DOS_HEADER start{};
        std::memcpy(&start, base, sizeof(start));

        IMAGE_NT_HEADERS headers{};
        std::memcpy(&headers, base + start.e_lfanew, sizeof(headers));

        return headers.FileHeader.TimeDateStamp == BuildTime;
    }
}