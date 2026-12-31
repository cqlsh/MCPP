// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#pragma once

#include <cstddef>

namespace MCPP::API::Bridge
{
    struct Text
    {
        const char* data = nullptr;
        std::size_t size = 0;
    };
}