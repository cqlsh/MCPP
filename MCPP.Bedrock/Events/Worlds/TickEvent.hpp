// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#pragma once

#include "MCPP.Bedrock/Server/Hooks/Hook.hpp"
#include "MCPP.Bedrock/Server/Hooks/ServerFunction.hpp"

namespace MCPP::Bedrock::Events::Worlds
{
    class TickEvent
    {
    public:
        static Server::Hooks::Hook GetHook();
        static Server::Hooks::ServerFunction GetStopFunction();
    };
}