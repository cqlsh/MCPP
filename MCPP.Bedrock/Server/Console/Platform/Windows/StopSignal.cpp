// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Server/Console/StopSignal.hpp"

#include <atomic>

#include <Windows.h>

namespace MCPP::Bedrock::Server::Console
{
    namespace
    {
        std::atomic<bool> isReceived = false;

        BOOL WINAPI OnSignal(DWORD signal)
        {
            isReceived = true;

            if (signal != CTRL_C_EVENT && signal != CTRL_BREAK_EVENT)
            {
                Sleep(INFINITE);
            }

            return TRUE;
        }
    }

    void StopSignal::Catch()
    {
        SetConsoleCtrlHandler(&OnSignal, TRUE);
    }

    bool StopSignal::Take()
    {
        return isReceived.exchange(false);
    }
}