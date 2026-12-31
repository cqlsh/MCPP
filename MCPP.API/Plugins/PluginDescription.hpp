// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#pragma once

#include <string_view>

namespace MCPP::API::Plugins
{
    struct PluginDescription
    {
        std::string_view name;
        std::string_view version;
    };
}