// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#pragma once

#include "MCPP.API/Bridge/Handle.hpp"
#include "MCPP.API/Bridge/ServerCalls.hpp"

namespace MCPP::API::Bridge::Plugins
{
    struct PluginCalls
    {
        void (*enable)(const ServerCalls& server, Handle plugin) = nullptr;
        void (*disable)() = nullptr;
    };
}