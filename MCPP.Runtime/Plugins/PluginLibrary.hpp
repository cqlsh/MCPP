// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#pragma once

#include <filesystem>
#include <utility>

#include "MCPP.API/Bridge/Plugins/PluginEntry.hpp"

namespace MCPP::Runtime::Plugins
{
    class PluginLibrary
    {
    public:
        PluginLibrary() = default;

        PluginLibrary(PluginLibrary&& other) noexcept
            : m_handle(std::exchange(other.m_handle, nullptr))
        {}

        ~PluginLibrary();

        bool Open(const std::filesystem::path& path);
        const API::Bridge::Plugins::PluginEntry* FindEntry() const;

    private:
        static constexpr const char* EntrySymbol = "MCPPPluginEntry";

        void* m_handle = nullptr;
    };
}