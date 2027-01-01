// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Runtime/Plugins/PluginLibrary.hpp"

#include <bit>
#include <filesystem>

#include <Windows.h>

#include "MCPP.API/Bridge/Plugins/PluginEntry.hpp"

namespace MCPP::Runtime::Plugins
{
    PluginLibrary::~PluginLibrary()
    {
        if (m_handle != nullptr)
        {
            FreeLibrary(static_cast<HMODULE>(m_handle));
        }
    }

    bool PluginLibrary::Open(const std::filesystem::path& path)
    {
        m_handle = LoadLibraryExW
        (
            path.c_str(),
            nullptr,
            LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR | LOAD_LIBRARY_SEARCH_DEFAULT_DIRS
        );

        return m_handle != nullptr;
    }

    const API::Bridge::Plugins::PluginEntry* PluginLibrary::FindEntry() const
    {
        return std::bit_cast<const API::Bridge::Plugins::PluginEntry*>
        (
            GetProcAddress(static_cast<HMODULE>(m_handle), EntrySymbol)
        );
    }
}