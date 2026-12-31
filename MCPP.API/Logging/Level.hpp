// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#pragma once

#include <cstdint>

namespace MCPP::API::Logging
{
    enum class Level : std::uint8_t
    {
        Info = 0,
        Warning = 1,
        Severe = 2
    };
}