// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#pragma once

#include "MCPP.API/Bridge/Export.hpp"
#include "MCPP.API/Bridge/Plugins/PluginAdapter.hpp"
#include "MCPP.API/Bridge/Plugins/PluginEntry.hpp"

#define MCPP_PLUGIN(type) \
    extern "C" MCPP_EXPORT constexpr ::MCPP::API::Bridge::Plugins::PluginEntry MCPPPluginEntry \
        = ::MCPP::API::Bridge::Plugins::PluginAdapter<type>::Entry

extern "C" MCPP_EXPORT const MCPP::API::Bridge::Plugins::PluginEntry MCPPPluginEntry;