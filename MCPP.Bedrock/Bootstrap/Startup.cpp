// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Bootstrap/Startup.hpp"

#include <cstdio>
#include <tuple>

namespace MCPP::Bedrock::Bootstrap
{
    void Startup::Run()
    {
        std::ignore = std::fputs("MC++ is loaded.\n", stdout);
        std::ignore = std::fflush(stdout);
    }
}