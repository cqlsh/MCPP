// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Runtime/Plugins/PluginLibrary.hpp"

#include <filesystem>

#include <dlfcn.h>

#include "MCPP.API/Bridge/Plugins/PluginEntry.hpp"

namespace MCPP::Runtime::Plugins
{
    PluginLibrary::~PluginLibrary()
    {
        if (m_handle != nullptr)
        {
            dlclose(m_handle);
        }
    }

    bool PluginLibrary::Open(const std::filesystem::path& path)
    {
        m_handle = dlopen(path.c_str(), RTLD_NOW | RTLD_LOCAL);
        return m_handle != nullptr;
    }

    const API::Bridge::Plugins::PluginEntry* PluginLibrary::FindEntry() const
    {
        return static_cast<const API::Bridge::Plugins::PluginEntry*>(dlsym(m_handle, EntrySymbol));
    }
}