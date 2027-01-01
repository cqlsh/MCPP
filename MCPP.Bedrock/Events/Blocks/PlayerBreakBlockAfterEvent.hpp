// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#pragma once

#include <cstdint>

namespace MCPP::Bedrock::Events::Blocks
{
    class PlayerBreakBlockAfterEvent
    {
    public:
        static void Report(std::uintptr_t message);
    };
}