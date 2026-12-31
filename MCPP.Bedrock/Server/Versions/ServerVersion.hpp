// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#pragma once

namespace MCPP::Bedrock::Server::Versions
{
    class ServerVersion
    {
    public:
        static constexpr const char* Supported = "1.26.71.1";

        static bool IsSupported();
    };
}