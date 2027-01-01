// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#pragma once

#include <exception>
#include <optional>
#include <string>
#include <string_view>

#include "MCPP.API/Bridge/Connection.hpp"
#include "MCPP.API/Bridge/Handle.hpp"
#include "MCPP.API/Bridge/Hidden.hpp"
#include "MCPP.API/Bridge/Plugins/PluginEntry.hpp"
#include "MCPP.API/Bridge/ServerCalls.hpp"
#include "MCPP.API/Bridge/Text.hpp"
#include "MCPP.API/Logging/Logger.hpp"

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

            const bool isEnabled = Run("OnEnable", []
            {
                m_plugin.emplace();
                m_plugin->OnEnable();
            });

            if (!isEnabled)
            {
                m_plugin.reset();
            }
        }

        static void Disable()
        {
            if (!m_plugin.has_value())
            {
                return;
            }

            Run("OnDisable", [] { m_plugin->OnDisable(); });
            m_plugin.reset();
        }

        static constexpr PluginEntry Entry
        {
            .name = Text{.data = TPlugin::Description.name.data(), .size = TPlugin::Description.name.size()},
            .version = Text{.data = TPlugin::Description.version.data(), .size = TPlugin::Description.version.size()},
            .calls = {.enable = &Enable, .disable = &Disable}
        };

    private:
        template <typename TAction>
        static bool Run([[maybe_unused]] std::string_view name, const TAction& action)
        {
#ifdef __cpp_exceptions
            try
            {
                action();
                return true;
            }
            catch (const std::exception& exception)
            {
                API::Logging::Logger::Severe(std::string{name} + " failed: " + exception.what());
            }
            catch (...)
            {
                API::Logging::Logger::Severe(std::string{name} + " failed.");
            }

            return false;
#else
            action();
            return true;
#endif
        }

        static inline std::optional<TPlugin> m_plugin;
    };
}