// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#pragma once

namespace MCPP::Bedrock::Server::Console
{
    class StopSignal
    {
    public:
        static void Catch();
        static bool Take();
    };
}