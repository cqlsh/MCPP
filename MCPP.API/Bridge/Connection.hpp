// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#pragma once

#include "MCPP.API/Bridge/Handle.hpp"
#include "MCPP.API/Bridge/Hidden.hpp"
#include "MCPP.API/Bridge/ServerCalls.hpp"

namespace MCPP::API::Bridge
{
    struct MCPP_HIDDEN Connection
    {
        static inline ServerCalls server;
        static inline Handle plugin;
    };
}