// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Runtime/Launcher/Console.hpp"

#include <Windows.h>

namespace MCPP::Runtime::Launcher
{
    bool Console::HasOwnWindow()
    {
        DWORD process = 0;
        DWORD mode = 0;

        return GetConsoleWindow() != nullptr &&
            GetConsoleProcessList(&process, 1) == 1 &&
            GetConsoleMode(GetStdHandle(STD_INPUT_HANDLE), &mode) != FALSE;
    }
}