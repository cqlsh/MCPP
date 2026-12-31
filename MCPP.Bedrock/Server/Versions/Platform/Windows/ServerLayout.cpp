// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Server/Versions/ServerLayout.hpp"

#include <cstddef>

#include "MCPP.Bedrock/Server/Hooks/HookTarget.hpp"
#include "MCPP.Bedrock/Server/Scanning/Pattern.hpp"

namespace MCPP::Bedrock::Server::Versions
{
    const Hooks::HookTarget ServerLayout::PlayerJoinFunction{
        "55 41 57 41 56 41 55 41 54 56 57 53 B8 08 1C 00 00 E8 ?? ?? ?? ?? 48 29 C4 48 8D AC 24", 5
    };

    const Hooks::HookTarget ServerLayout::PlayerLeaveFunction{
        "55 41 57 41 56 41 55 41 54 56 57 53 48 81 EC ?? ?? ?? ?? 48 8D AC 24 ?? ?? ?? ?? 48 C7 85 ?? ?? ?? ?? "
        "FE FF FF FF 48 89 D6 48 89 CF 48 8B 4A",
        5
    };

    const Scanning::Pattern ServerLayout::PlayerIDFunction{
        "56 48 83 EC 30 48 8B 51 ?? 8B 41 ?? 44 8B 42 ?? 4C 8B 4A ?? 45 29 C8 41 C1 E8 03 41 FF C8 41 81 E0 AF 57 F9 18"
    };

    const std::size_t ServerLayout::PlayerNameOffset = 0xC00;
}