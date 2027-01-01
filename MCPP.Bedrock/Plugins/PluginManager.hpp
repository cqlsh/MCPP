// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#pragma once

#include <string_view>

#include "MCPP.API/Bridge/Handle.hpp"

namespace MCPP::Bedrock::Plugins
{
    class PluginManager
    {
    public:
        static void EnableAll();
        static void DisableAll();

        static std::string_view GetName(API::Bridge::Handle plugin);
    };
}