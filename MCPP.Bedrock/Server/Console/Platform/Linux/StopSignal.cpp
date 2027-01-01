// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Server/Console/StopSignal.hpp"

#include <array>
#include <atomic>

#include <signal.h>

namespace MCPP::Bedrock::Server::Console
{
    namespace
    {
        std::atomic<bool> isReceived = false;

        void OnSignal(int /*signal*/)
        {
            isReceived = true;
        }
    }

    void StopSignal::Catch()
    {
        struct sigaction action{};
        action.sa_handler = &OnSignal;
        action.sa_flags = SA_RESTART;

        for (const int signal : std::array{SIGINT, SIGTERM, SIGHUP})
        {
            struct sigaction current{};
            sigaction(signal, nullptr, &current);

            if (current.sa_handler != SIG_IGN)
            {
                sigaction(signal, &action, nullptr);
            }
        }
    }

    bool StopSignal::Take()
    {
        return isReceived.exchange(false);
    }
}