// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Plugins/PluginFile.hpp"

#include <filesystem>
#include <string>

#include <dlfcn.h>

namespace MCPP::Bedrock::Plugins
{
    bool PluginFile::IsLibrary(const std::filesystem::path& path)
    {
        return path.extension() == ".so";
    }

    std::string PluginFile::GetName(const std::filesystem::path& path)
    {
        return path.filename().string();
    }

    std::string PluginFile::GetLoadError()
    {
        return dlerror();
    }
}