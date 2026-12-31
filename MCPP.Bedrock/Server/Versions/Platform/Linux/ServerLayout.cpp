// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Server/Versions/ServerLayout.hpp"

#include <cstddef>

#include "MCPP.Bedrock/Server/Hooks/HookTarget.hpp"
#include "MCPP.Bedrock/Server/Scanning/Pattern.hpp"

namespace MCPP::Bedrock::Server::Versions
{
    const Hooks::HookTarget ServerLayout::PlayerJoinFunction{
        "55 41 57 41 56 41 55 41 54 53 48 81 EC ?? ?? ?? ?? 48 89 54 24 ?? 48 89 7C 24 ?? 48 8B 4E ?? 48 89 74 24", 5
    };

    const Hooks::HookTarget ServerLayout::PlayerLeaveFunction{
        "55 41 57 41 56 41 55 41 54 53 48 81 EC ?? ?? ?? ?? 89 D5 48 89 F3 49 89 FE 48 8B 4E ?? 8B 46 ?? 8B 51", 5
    };

    const Scanning::Pattern ServerLayout::PlayerIDFunction{
        "53 48 8B 4F ?? 8B 47 ?? 8B 51 ?? 48 8B 71 ?? 29 F2 C1 EA 03 FF CA 81 E2 AF 57 F9 18"
    };

    const std::size_t ServerLayout::PlayerNameOffset = 0xB40;
}