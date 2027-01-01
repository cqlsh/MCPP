// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#pragma once

namespace MCPP::Bedrock::Bridge::Logging
{
    struct LocalTime
    {
        static LocalTime GetCurrent();

        int year = 0;
        int month = 0;
        int day = 0;
        int hour = 0;
        int minute = 0;
        int second = 0;
        int millisecond = 0;
    };
}