// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#pragma once

#include <span>

#include "MCPP.Bedrock/Server/Hooks/Hook.hpp"
#include "MCPP.Bedrock/Server/Hooks/ServerFunction.hpp"

namespace MCPP::Bedrock::Server::Hooks
{
    class HookInstaller
    {
    public:
        static bool Install(std::span<const Hook> hooks, std::span<const ServerFunction> functions);
    };
}