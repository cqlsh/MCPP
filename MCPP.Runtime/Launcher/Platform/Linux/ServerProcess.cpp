// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Runtime/Launcher/ServerProcess.hpp"

#include <cerrno>
#include <expected>
#include <string>

#include <dlfcn.h>
#include <stdlib.h>
#include <unistd.h>

namespace MCPP::Runtime::Launcher
{
    namespace
    {
        void PrependVariable(const char* name, std::string value)
        {
            const char* const current = getenv(name);

            if (current != nullptr)
            {
                value.append(":").append(current);
            }

            setenv(name, value.c_str(), 1);
        }
    }

    std::expected<int, std::string> ServerProcess::Run()
    {
        if (dlopen("./libMCPP.Bedrock.so", RTLD_NOW) == nullptr)
        {
            return std::unexpected(dlerror());
        }

        PrependVariable("LD_LIBRARY_PATH", ".");
        PrependVariable("LD_PRELOAD", "./libMCPP.Bedrock.so");

        execl("./bedrock_server", "bedrock_server", nullptr);

        return std::unexpected("bedrock_server could not be started: error " + std::to_string(errno));
    }
}