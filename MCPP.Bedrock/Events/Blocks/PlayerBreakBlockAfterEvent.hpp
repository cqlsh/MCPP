// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#pragma once

#include "MCPP.Bedrock/Server/Hooks/Hook.hpp"

namespace MCPP::Bedrock::Events::Blocks
{
    class PlayerBreakBlockAfterEvent
    {
    public:
        static Server::Hooks::Hook GetHook();
    };
}