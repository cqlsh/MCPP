// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#pragma once

#include "MCPP.API/Bridge/Logging/LoggerCalls.hpp"

namespace MCPP::Bedrock::Bridge::Logging
{
    class ConsoleLogger
    {
    public:
        static API::Bridge::Logging::LoggerCalls GetCalls();
    };
}