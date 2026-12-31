// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#pragma once

#include <cstdint>

#include "MCPP.API/Bridge/Plugins/PluginCalls.hpp"
#include "MCPP.API/Bridge/Text.hpp"

namespace MCPP::API::Bridge::Plugins
{
    struct PluginEntry
    {
        static constexpr std::uint32_t BridgeVersion = 1;

        std::uint32_t bridgeVersion = BridgeVersion;
        Text name;
        Text version;
        PluginCalls calls;
    };
}