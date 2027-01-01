// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#pragma once

#include <cstdint>

namespace MCPP::Bedrock::Events::Players
{
    class PlayerSpawnAfterEvent
    {
    public:
        static void Report(std::uintptr_t message, bool isInitialSpawn);
    };
}