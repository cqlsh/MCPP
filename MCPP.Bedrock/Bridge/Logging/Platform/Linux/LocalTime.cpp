// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Bridge/Logging/LocalTime.hpp"

#include <ctime>
#include <tuple>

#include <time.h>

namespace MCPP::Bedrock::Bridge::Logging
{
    LocalTime LocalTime::GetCurrent()
    {
        std::timespec now{};
        std::ignore = std::timespec_get(&now, TIME_UTC);

        std::tm local{};
        std::ignore = localtime_r(&now.tv_sec, &local);

        return {
            .year = local.tm_year + 1900,
            .month = local.tm_mon + 1,
            .day = local.tm_mday,
            .hour = local.tm_hour,
            .minute = local.tm_min,
            .second = local.tm_sec,
            .millisecond = static_cast<int>(now.tv_nsec / 1'000'000)
        };
    }
}