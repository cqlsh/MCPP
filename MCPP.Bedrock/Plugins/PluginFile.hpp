// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#pragma once

#include <filesystem>
#include <string>

namespace MCPP::Bedrock::Plugins
{
    class PluginFile
    {
    public:
        static bool IsLibrary(const std::filesystem::path& path);
        static std::string GetName(const std::filesystem::path& path);
        static std::string GetLoadError();
    };
}