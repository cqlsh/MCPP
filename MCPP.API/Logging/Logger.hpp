// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#pragma once

#include <string_view>

#include "MCPP.API/Bridge/Connection.hpp"
#include "MCPP.API/Bridge/Text.hpp"
#include "MCPP.API/Logging/Level.hpp"

namespace MCPP::API::Logging
{
    class Logger
    {
    public:
        static void Log(Level level, const std::string_view& message)
        {
            Bridge::Connection::server.logger.log
            (
                Bridge::Connection::plugin,
                level,
                Bridge::Text{.data = message.data(), .size = message.size()}
            );
        }

        static void Info(const std::string_view& message)
        {
            Log(Level::Info, message);
        }

        static void Warning(const std::string_view& message)
        {
            Log(Level::Warning, message);
        }

        static void Severe(const std::string_view& message)
        {
            Log(Level::Severe, message);
        }
    };
}