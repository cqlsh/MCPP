// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#pragma once

#include <cstdint>

namespace MCPP::API::Bridge
{
    struct Handle
    {
        std::uint64_t value = 0;
    };
}