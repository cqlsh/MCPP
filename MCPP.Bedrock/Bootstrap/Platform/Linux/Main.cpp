// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include <string_view>

#include <errno.h>

#include "MCPP.Bedrock/Bootstrap/Startup.hpp"

namespace
{
    [[gnu::constructor]] void Load()
    {
        if (std::string_view{program_invocation_short_name} == "bedrock_server")
        {
            MCPP::Bedrock::Bootstrap::Startup::Run();
        }
    }
}