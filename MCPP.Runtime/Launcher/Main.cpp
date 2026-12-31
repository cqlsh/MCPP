// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include <cstdio>
#include <expected>
#include <string>
#include <tuple>

#include "MCPP.Runtime/Launcher/Console.hpp"
#include "MCPP.Runtime/Launcher/ServerProcess.hpp"

int main()
{
    const bool hasOwnWindow = MCPP::Runtime::Launcher::Console::HasOwnWindow();
    const std::expected<int, std::string> exitCode = MCPP::Runtime::Launcher::ServerProcess::Run();

    if (!exitCode.has_value())
    {
        const std::string message = "MC++: " + exitCode.error() + "\n";
        std::ignore = std::fputs(message.c_str(), stderr);

        if (hasOwnWindow)
        {
            std::ignore = std::fputs("Press Enter to close this window.\n", stderr);
            std::ignore = std::getchar();
        }

        return 1;
    }

    return *exitCode;
}