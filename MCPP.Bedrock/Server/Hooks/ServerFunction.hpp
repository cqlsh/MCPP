// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#pragma once

#include "MCPP.Bedrock/Server/Scanning/Pattern.hpp"

namespace MCPP::Bedrock::Server::Hooks
{
    struct ServerFunction
    {
        template <typename TFunction>
        ServerFunction(const Scanning::Pattern& functionPattern, TFunction** functionPointer)
            : pattern(functionPattern), pointer(static_cast<void*>(functionPointer))
        {
        }

        Scanning::Pattern pattern;
        void* pointer = nullptr;
    };
}