// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#pragma once

#include <expected>
#include <string>

namespace MCPP::Runtime::Launcher
{
    class ServerProcess
    {
    public:
        static std::expected<int, std::string> Run();
    };
}