// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Server/Versions/ServerLayout.hpp"

#include <cstddef>

#include "MCPP.Bedrock/Server/Hooks/HookTarget.hpp"
#include "MCPP.Bedrock/Server/Scanning/Pattern.hpp"

namespace MCPP::Bedrock::Server::Versions
{
    const Hooks::HookTarget ServerLayout::WorldLoadFunction{
        "55 41 56 56 57 53 48 81 EC 90 00 00 00 48 8D AC 24 80 00 00 00 "
        "48 C7 45 08 FE FF FF FF 48 89 D7 48 89 CE 48 8B 99 08 05 00 00", 5
    };

    const Hooks::HookTarget ServerLayout::TickFunction{
        "55 56 57 53 48 81 EC B8 00 00 00 48 8D AC 24 80 00 00 00 48 C7 45 30 FE FF FF FF 48 89 CF 8B 05", 11
    };

    const Hooks::HookTarget ServerLayout::ShutdownFunction{
        "55 41 57 41 56 41 55 41 54 56 57 53 48 81 EC F8 00 00 00 48 8D AC 24 80 00 00 00 "
        "48 C7 45 70 FE FF FF FF 48 89 CE 48 8B 89 E8 05 00 00", 5
    };

    const Hooks::HookTarget ServerLayout::PlayerJoinFunction{
        "55 41 57 41 56 41 55 41 54 56 57 53 B8 08 1C 00 00 E8 ?? ?? ?? ?? 48 29 C4 48 8D AC 24", 5
    };

    const Hooks::HookTarget ServerLayout::PlayerLeaveFunction{
        "55 41 57 41 56 41 55 41 54 56 57 53 48 81 EC ?? ?? ?? ?? 48 8D AC 24 ?? ?? ?? ?? 48 C7 85 ?? ?? ?? ?? "
        "FE FF FF FF 48 89 D6 48 89 CF 48 8B 4A",
        5
    };

    const Hooks::HookTarget ServerLayout::PlayerEventFunction{
        "55 56 57 48 81 EC 70 01 00 00 48 8D AC 24 80 00 00 00 48 C7 85 E8 00 00 00 FE FF FF FF 4C 89 C7", 10
    };

    const Hooks::HookTarget ServerLayout::PlayerAfterEventFunction{
        "55 56 57 53 48 81 EC 38 02 00 00 48 8D AC 24 80 00 00 00 48 C7 85 B0 01 00 00 FE FF FF FF 4C 89 C7", 11
    };

    const Hooks::HookTarget ServerLayout::PlayerPlaceBlockFunction{
        "55 41 57 41 56 56 57 53 48 81 EC ?? ?? ?? ?? 48 8D AC 24 ?? ?? ?? ?? 48 C7 45 ?? FE FF FF FF "
        "4C 89 CF 4D 89 C6 48 89 D6 48 8B 8A",
        5
    };

    const Hooks::HookTarget ServerLayout::EntityAfterEventFunction{
        "55 41 57 41 56 41 55 41 54 56 57 53 48 81 EC ?? ?? ?? ?? 48 8D AC 24 ?? ?? ?? ?? 48 C7 85 ?? ?? ?? ?? "
        "FE FF FF FF 48 83 79 60 00",
        5
    };

    const Scanning::Pattern ServerLayout::StopFunction{
        "48 8B 0D ?? ?? ?? ?? E9 ?? ?? ?? ?? CC CC CC CC 56 57 48 83 EC 28 48 89 CE 48 8D 05"
    };

    const Scanning::Pattern ServerLayout::EntityIDFunction{
        "56 48 83 EC 30 48 8B 51 ?? 8B 41 ?? 44 8B 42 ?? 4C 8B 4A ?? 45 29 C8 41 C1 E8 03 41 FF C8 41 81 E0 AF 57 F9 18"
    };

    const Scanning::Pattern ServerLayout::EntityNameTagFunction{
        "56 48 83 EC 20 48 8B 81 ?? ?? ?? ?? 48 85 C0 74 ?? 8B 50 08 48 8B 08 29 CA 81 E2 F8 FF 07 00 48 8D 05 "
        "?? ?? ?? ?? 83 FA 21 72 ?? 48 8B 71 20"
    };

    const Scanning::Pattern ServerLayout::FindPlayerFunction{
        "56 57 53 4C 8B 59 08 8B 49 10 4D 8B 4B 48 4D 8B 53 50 4D 29 CA 49 C1 EA 03 41 8D 42 FF 25 26 92 2C 12"
    };

    const Scanning::Pattern ServerLayout::FindEntityFunction{
        "48 83 EC 78 48 8B 81 ?? ?? ?? ?? 48 89 54 24 30 48 83 FA FF 74 65"
    };

    const std::size_t ServerLayout::EntityDefinitionOffset = 0xA0;
    const std::size_t ServerLayout::EntityTypeIDOffset = 0x48;
    const std::size_t ServerLayout::PlayerNameOffset = 0xC00;
    const std::size_t ServerLayout::PlayerDimensionOffset = 0x1F0;
    const std::size_t ServerLayout::PlayerWorldOffset = 0x200;
    const std::size_t ServerLayout::PlayerLocationOffset = 0x248;
    const std::size_t ServerLayout::PlayerEventKindOffset = 0xB0;
    const std::size_t ServerLayout::ChatSenderOffset = 0x48;
    const std::size_t ServerLayout::PlayerAfterEventKindOffset = 0x178;
    const std::size_t ServerLayout::BrokenBlockLocationOffset = 0x18;
    const std::size_t ServerLayout::BrokenBlockOffset = 0x28;
    const std::size_t ServerLayout::FromDimensionOffset = 0x18;
    const std::size_t ServerLayout::FromLocationOffset = 0x1C;
    const std::size_t ServerLayout::ToDimensionOffset = 0x28;
    const std::size_t ServerLayout::EntityAfterEventKindOffset = 0x128;
    const std::size_t ServerLayout::DamageSourceOffset = 0x18;
    const std::size_t ServerLayout::DamageCauseOffset = 0x8;
    const std::size_t ServerLayout::HasDamagingEntityFunctionOffset = 0x8;
    const std::size_t ServerLayout::HasDamagingProjectileFunctionOffset = 0x10;
    const std::size_t ServerLayout::DamagingEntityOffset = 0x40;
    const std::size_t ServerLayout::DamagingProjectileOffset = 0x78;
    const std::size_t ServerLayout::BlockTypeOffset = 0x68;
    const std::size_t ServerLayout::BlockTypeIDOffset = 0xF0;
    const std::size_t ServerLayout::RegistryEntitiesOffset = 0x30;
    const std::size_t ServerLayout::WorldDimensionsOffset = 0x318;
    const std::size_t ServerLayout::DimensionManagerOffset = 0x18;
    const std::size_t ServerLayout::DimensionStorageOffset = 0x10;
    const std::size_t ServerLayout::DimensionMapOffset = 0x18;
    const std::size_t ServerLayout::DimensionIDOffset = 0x180;
}