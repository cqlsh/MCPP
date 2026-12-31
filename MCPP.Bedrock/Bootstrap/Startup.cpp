// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Bootstrap/Startup.hpp"

#include <cstdio>
#include <tuple>

#include "MCPP.Bedrock/Server/Versions/ServerVersion.hpp"

namespace MCPP::Bedrock::Bootstrap
{
    void Startup::Run()
    {
        using Server::Versions::ServerVersion;

        if (ServerVersion::IsSupported())
        {
            std::ignore = std::fputs("MC++ is loaded.\n", stdout);
        }
        else
        {
            std::ignore = std::printf("MC++ is off, it only supports server version %s.\n", ServerVersion::Supported);
        }

        std::ignore = std::fflush(stdout);
    }
}