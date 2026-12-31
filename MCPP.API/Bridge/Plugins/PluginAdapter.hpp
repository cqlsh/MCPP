// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#pragma once

#include <optional>

#include "MCPP.API/Bridge/Connection.hpp"
#include "MCPP.API/Bridge/Handle.hpp"
#include "MCPP.API/Bridge/Hidden.hpp"
#include "MCPP.API/Bridge/Plugins/PluginEntry.hpp"
#include "MCPP.API/Bridge/ServerCalls.hpp"
#include "MCPP.API/Bridge/Text.hpp"

namespace MCPP::API::Bridge::Plugins
{
    template <typename TPlugin>
    class MCPP_HIDDEN PluginAdapter
    {
    public:
        static void Enable(const ServerCalls& server, Handle plugin)
        {
            Connection::server = server;
            Connection::plugin = plugin;

            m_plugin.emplace();
            m_plugin->OnEnable();
        }

        static void Disable()
        {
            if (!m_plugin.has_value())
            {
                return;
            }

            m_plugin->OnDisable();
            m_plugin.reset();
        }

        static constexpr PluginEntry Entry
        {
            .name = Text{.data = TPlugin::Description.name.data(), .size = TPlugin::Description.name.size()},
            .version = Text{.data = TPlugin::Description.version.data(), .size = TPlugin::Description.version.size()},
            .calls = {.enable = &Enable, .disable = &Disable}
        };

    private:
        static inline std::optional<TPlugin> m_plugin;
    };
}