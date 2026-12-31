// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#pragma once

#include "MCPP.API/Bridge/Handle.hpp"
#include "MCPP.API/Bridge/Text.hpp"
#include "MCPP.API/Logging/Level.hpp"

namespace MCPP::API::Bridge::Logging
{
    struct LoggerCalls
    {
        void (*log)(Handle plugin, API::Logging::Level level, Text message) = nullptr;
    };
}