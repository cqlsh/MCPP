// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#pragma once

#include <cstddef>

#include "MCPP.Bedrock/Server/Hooks/HookTarget.hpp"
#include "MCPP.Bedrock/Server/Scanning/Pattern.hpp"

namespace MCPP::Bedrock::Server::Versions
{
    class ServerLayout
    {
    public:
        static const Hooks::HookTarget WorldLoadFunction;
        static const Hooks::HookTarget ShutdownFunction;
        static const Hooks::HookTarget PlayerJoinFunction;
        static const Hooks::HookTarget PlayerLeaveFunction;
        static const Hooks::HookTarget PlayerEventFunction;
        static const Hooks::HookTarget PlayerAfterEventFunction;
        static const Hooks::HookTarget PlayerPlaceBlockFunction;
        static const Scanning::Pattern PlayerIDFunction;
        static const Scanning::Pattern FindPlayerFunction;
        static const std::size_t PlayerNameOffset;
        static const std::size_t PlayerWorldOffset;
        static const std::size_t PlayerLocationOffset;
        static const std::size_t PlayerEventKindOffset;
        static const std::size_t ChatSenderOffset;
        static const std::size_t PlayerAfterEventKindOffset;
        static const std::size_t BrokenBlockLocationOffset;
        static const std::size_t BrokenBlockOffset;
        static const std::size_t FromDimensionOffset;
        static const std::size_t FromLocationOffset;
        static const std::size_t ToDimensionOffset;
        static const std::size_t BlockTypeOffset;
        static const std::size_t BlockTypeIDOffset;
        static const std::size_t RegistryEntitiesOffset;
        static const std::size_t WorldDimensionsOffset;
        static const std::size_t DimensionManagerOffset;
        static const std::size_t DimensionStorageOffset;
        static const std::size_t DimensionMapOffset;
        static const std::size_t DimensionIDOffset;
    };
}