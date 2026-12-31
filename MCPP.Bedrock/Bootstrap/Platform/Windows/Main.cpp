// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include <Windows.h>

#include "MCPP.Bedrock/Bootstrap/Startup.hpp"

extern "C" BOOL WINAPI DllMain(HINSTANCE /*library*/, DWORD reason, LPVOID /*reserved*/)
{
    if (reason == DLL_PROCESS_ATTACH)
    {
        MCPP::Bedrock::Bootstrap::Startup::Run();
    }

    return TRUE;
}