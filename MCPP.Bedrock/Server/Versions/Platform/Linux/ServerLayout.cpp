// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Server/Versions/ServerLayout.hpp"

#include <cstddef>

#include "MCPP.Bedrock/Server/Hooks/HookTarget.hpp"
#include "MCPP.Bedrock/Server/Scanning/Pattern.hpp"

namespace MCPP::Bedrock::Server::Versions
{
    const Hooks::HookTarget ServerLayout::WorldLoadFunction{
        "41 57 41 56 41 54 53 48 83 EC 68 49 89 F6 48 89 FB 4C 8B BF 58 04 00 00", 6
    };

    const Hooks::HookTarget ServerLayout::TickFunction{
        "55 41 57 41 56 53 48 83 EC 58 49 89 FE 0F B6 05 ?? ?? ?? ?? 84 C0 0F 84", 5
    };

    const Hooks::HookTarget ServerLayout::ShutdownFunction{
        "55 41 57 41 56 41 55 41 54 53 48 81 EC C8 00 00 00 48 89 FB 48 8B BF A8 05 00 00", 5
    };

    const Hooks::HookTarget ServerLayout::PlayerJoinFunction{
        "55 41 57 41 56 41 55 41 54 53 48 81 EC ?? ?? ?? ?? 48 89 54 24 ?? 48 89 7C 24 ?? 48 8B 4E ?? 48 89 74 24", 5
    };

    const Hooks::HookTarget ServerLayout::PlayerLeaveFunction{
        "55 41 57 41 56 41 55 41 54 53 48 81 EC ?? ?? ?? ?? 89 D5 48 89 F3 49 89 FE 48 8B 4E ?? 8B 46 ?? 8B 51", 5
    };

    const Hooks::HookTarget ServerLayout::PlayerEventFunction{
        "41 57 41 56 41 54 53 48 81 EC 18 01 00 00 49 89 D7 49 89 FE 48 8B 06 48 89 F7 48 89 D6 FF 50 10", 6
    };

    const Hooks::HookTarget ServerLayout::PlayerAfterEventFunction{
        "41 57 41 56 53 48 81 EC F0 01 00 00 49 89 D6 48 89 FB 48 8B 06 48 89 F7 48 89 D6 FF 50 10", 5
    };

    const Hooks::HookTarget ServerLayout::PlayerPlaceBlockFunction{
        "41 57 41 56 41 55 41 54 53 48 81 EC ?? ?? ?? ?? 49 89 CF 49 89 D4 48 89 F3 48 8B BE", 6
    };

    const Hooks::HookTarget ServerLayout::EntityAfterEventFunction{
        "55 41 57 41 56 41 55 41 54 53 48 81 EC ?? ?? ?? ?? 48 83 7F 68 00", 5
    };

    const Scanning::Pattern ServerLayout::StopFunction{
        "48 8B 3D ?? ?? ?? ?? E9 ?? ?? ?? ?? CC CC CC CC 41 56 53 50 48 8D 05"
    };

    const Scanning::Pattern ServerLayout::EntityIDFunction{
        "53 48 8B 4F ?? 8B 47 ?? 8B 51 ?? 48 8B 71 ?? 29 F2 C1 EA 03 FF CA 81 E2 AF 57 F9 18"
    };

    const Scanning::Pattern ServerLayout::EntityNameTagFunction{
        "53 48 8B 87 ?? ?? ?? ?? 48 85 C0 74 ?? 8B 50 08 48 8B 08 29 CA 81 E2 F8 FF 07 00 48 8D 05 ?? ?? ?? ?? "
        "83 FA 21 72 ?? 48 8B 59 20"
    };

    const Scanning::Pattern ServerLayout::FindPlayerFunction{
        "53 4C 8B 47 08 8B 47 10 49 8B 50 38 49 8B 78 40 48 29 D7 48 C1 EF 03 8D 4F FF 81 E1 26 92 2C 12"
    };

    const Scanning::Pattern ServerLayout::FindEntityFunction{
        "41 56 53 48 83 EC 48 48 8B 87 ?? ?? ?? ?? 48 89 74 24 08 48 83 FE FF 74"
    };

    const std::size_t ServerLayout::EntityDefinitionOffset = 0x98;
    const std::size_t ServerLayout::EntityTypeIDOffset = 0x30;
    const std::size_t ServerLayout::PlayerNameOffset = 0xB40;
    const std::size_t ServerLayout::PlayerDimensionOffset = 0x1E0;
    const std::size_t ServerLayout::PlayerWorldOffset = 0x1F0;
    const std::size_t ServerLayout::PlayerLocationOffset = 0x230;
    const std::size_t ServerLayout::PlayerEventKindOffset = 0x98;
    const std::size_t ServerLayout::ChatSenderOffset = 0x38;
    const std::size_t ServerLayout::PlayerAfterEventKindOffset = 0x178;
    const std::size_t ServerLayout::BrokenBlockLocationOffset = 0x18;
    const std::size_t ServerLayout::BrokenBlockOffset = 0x28;
    const std::size_t ServerLayout::FromDimensionOffset = 0x18;
    const std::size_t ServerLayout::FromLocationOffset = 0x1C;
    const std::size_t ServerLayout::ToDimensionOffset = 0x28;
    const std::size_t ServerLayout::EntityAfterEventKindOffset = 0x130;
    const std::size_t ServerLayout::DamageSourceOffset = 0x18;
    const std::size_t ServerLayout::DamageCauseOffset = 0x8;
    const std::size_t ServerLayout::HasDamagingEntityFunctionOffset = 0x10;
    const std::size_t ServerLayout::HasDamagingProjectileFunctionOffset = 0x18;
    const std::size_t ServerLayout::DamagingEntityOffset = 0x38;
    const std::size_t ServerLayout::DamagingProjectileOffset = 0x68;
    const std::size_t ServerLayout::BlockTypeOffset = 0x68;
    const std::size_t ServerLayout::BlockTypeIDOffset = 0xD8;
    const std::size_t ServerLayout::RegistryEntitiesOffset = 0x28;
    const std::size_t ServerLayout::WorldDimensionsOffset = 0x2F0;
    const std::size_t ServerLayout::DimensionManagerOffset = 0x18;
    const std::size_t ServerLayout::DimensionStorageOffset = 0x10;
    const std::size_t ServerLayout::DimensionMapOffset = 0x18;
    const std::size_t ServerLayout::DimensionIDOffset = 0x158;
}