// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Bridge/Logging/LocalTime.hpp"

#include <Windows.h>

namespace MCPP::Bedrock::Bridge::Logging
{
    LocalTime LocalTime::GetCurrent()
    {
        SYSTEMTIME now{};
        GetLocalTime(&now);

        return {
            .year = now.wYear,
            .month = now.wMonth,
            .day = now.wDay,
            .hour = now.wHour,
            .minute = now.wMinute,
            .second = now.wSecond,
            .millisecond = now.wMilliseconds
        };
    }
}