// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#pragma once

#include <bit>
#include <cstdint>

#include "MCPP.Bedrock/Server/Hooks/HookTarget.hpp"

namespace MCPP::Bedrock::Server::Hooks
{
    struct Hook
    {
        template <typename TFunction>
        Hook(const HookTarget& hookTarget, TFunction* newFunction, TFunction** oldFunction)
            : target(hookTarget), replacement(std::bit_cast<std::uintptr_t>(newFunction)),
              original(static_cast<void*>(oldFunction))
        {
        }

        HookTarget target;
        std::uintptr_t replacement = 0;
        void* original = nullptr;
    };
}