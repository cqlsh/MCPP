// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Bootstrap/Startup.hpp"

#include <array>
#include <cstdio>
#include <tuple>

#include "MCPP.Bedrock/Events/Blocks/PlayerBreakBlockAfterEvent.hpp"
#include "MCPP.Bedrock/Events/Players/ChatSendAfterEvent.hpp"
#include "MCPP.Bedrock/Events/Players/PlayerJoinAfterEvent.hpp"
#include "MCPP.Bedrock/Events/Players/PlayerLeaveAfterEvent.hpp"
#include "MCPP.Bedrock/Events/Worlds/ShutdownEvent.hpp"
#include "MCPP.Bedrock/Events/Worlds/WorldLoadAfterEvent.hpp"
#include "MCPP.Bedrock/Server/Entities/Player.hpp"
#include "MCPP.Bedrock/Server/Hooks/HookInstaller.hpp"
#include "MCPP.Bedrock/Server/Versions/ServerVersion.hpp"

namespace MCPP::Bedrock::Bootstrap
{
    void Startup::Run()
    {
        using Server::Versions::ServerVersion;

        const std::array hooks{
            Events::Worlds::WorldLoadAfterEvent::GetHook(), Events::Worlds::ShutdownEvent::GetHook(),
            Events::Players::PlayerJoinAfterEvent::GetHook(), Events::Players::PlayerLeaveAfterEvent::GetHook(),
            Events::Players::ChatSendAfterEvent::GetHook(), Events::Blocks::PlayerBreakBlockAfterEvent::GetHook()
        };
        const std::array functions{
            Server::Entities::Player::GetIDFunction(), Server::Entities::Player::GetFindFunction()
        };

        if (!ServerVersion::IsSupported())
        {
            std::ignore = std::printf("MC++ is off, it only supports server version %s.\n", ServerVersion::Supported);
        }
        else if (!Server::Hooks::HookInstaller::Install(hooks, functions))
        {
            std::ignore = std::fputs("MC++ is off, it could not connect to the server.\n", stdout);
        }
        else
        {
            std::ignore = std::fputs("MC++ is loaded.\n", stdout);
        }

        std::ignore = std::fflush(stdout);
    }
}