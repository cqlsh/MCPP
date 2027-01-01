// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Events/Players/ChatSendAfterEvent.hpp"

#include <bit>
#include <cstdint>
#include <format>
#include <optional>

#include "MCPP.API/Logging/Logger.hpp"
#include "MCPP.Bedrock/Server/Entities/Player.hpp"
#include "MCPP.Bedrock/Server/Hooks/Hook.hpp"
#include "MCPP.Bedrock/Server/Strings/ServerString.hpp"
#include "MCPP.Bedrock/Server/Versions/ServerLayout.hpp"

namespace MCPP::Bedrock::Events::Players
{
    namespace
    {
        constexpr std::uint8_t ChatKind = 0;
        constexpr std::uint32_t AllowedResult = 1;

        std::uintptr_t (*original)(std::uintptr_t, std::uintptr_t, std::uintptr_t) = nullptr;

        std::uintptr_t OnPlayerEvent(std::uintptr_t coordinator, std::uintptr_t handler, std::uintptr_t event)
        {
            using Server::Entities::Player;
            using Server::Versions::ServerLayout;

            const std::uintptr_t result = original(coordinator, handler, event);

            if (*std::bit_cast<const std::uint8_t*>(event + ServerLayout::PlayerEventKindOffset) != ChatKind
                || static_cast<std::uint32_t>(result) != AllowedResult)
            {
                return result;
            }

            const std::uintptr_t message = *std::bit_cast<const std::uintptr_t*>(event);
            const std::optional<Player> sender = Player::Find(message + ServerLayout::ChatSenderOffset);

            if (sender.has_value())
            {
                API::Logging::Logger::Info(
                    std::format(
                        "{} with the ID {} wrote: {}", sender->GetName(),
                        std::bit_cast<std::int64_t>(sender->GetID().value), Server::Strings::ServerString::Read(message)
                    )
                );
            }

            return result;
        }
    }

    Server::Hooks::Hook ChatSendAfterEvent::GetHook()
    {
        return {Server::Versions::ServerLayout::PlayerEventFunction, &OnPlayerEvent, &original};
    }
}