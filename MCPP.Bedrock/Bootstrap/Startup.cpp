// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Bootstrap/Startup.hpp"

#include <array>
#include <format>

#include "MCPP.API/Bridge/Connection.hpp"
#include "MCPP.API/Logging/Logger.hpp"
#include "MCPP.Bedrock/Bridge/Logging/ConsoleLogger.hpp"
#include "MCPP.Bedrock/Events/Blocks/PlayerBreakBlockAfterEvent.hpp"
#include "MCPP.Bedrock/Events/Blocks/PlayerPlaceBlockAfterEvent.hpp"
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
        using API::Logging::Logger;
        using Server::Versions::ServerVersion;

        API::Bridge::Connection::server = {.logger = Bridge::Logging::ConsoleLogger::GetCalls()};

        const std::array hooks{
            Events::Worlds::WorldLoadAfterEvent::GetHook(), Events::Worlds::ShutdownEvent::GetHook(),
            Events::Players::PlayerJoinAfterEvent::GetHook(), Events::Players::PlayerLeaveAfterEvent::GetHook(),
            Events::Players::ChatSendAfterEvent::GetHook(), Events::Blocks::PlayerBreakBlockAfterEvent::GetHook(),
            Events::Blocks::PlayerPlaceBlockAfterEvent::GetHook()
        };
        const std::array functions{
            Server::Entities::Player::GetIDFunction(), Server::Entities::Player::GetFindFunction()
        };

        if (!ServerVersion::IsSupported())
        {
            Logger::Severe(std::format("MC++ is off, it only supports server version {}.", ServerVersion::Supported));
        }
        else if (!Server::Hooks::HookInstaller::Install(hooks, functions))
        {
            Logger::Severe("MC++ is off, it could not connect to the server.");
        }
        else
        {
            Logger::Info("MC++ is loaded.");
        }
    }
}