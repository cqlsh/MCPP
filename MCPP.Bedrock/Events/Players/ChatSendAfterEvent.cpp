// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Events/Players/ChatSendAfterEvent.hpp"

#include <bit>
#include <cinttypes>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <optional>
#include <string>
#include <string_view>
#include <tuple>

#include "MCPP.API/Bridge/Handle.hpp"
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

        std::string MakePrintable(std::string_view text)
        {
            std::string printable{text};

            for (std::size_t index = 0; index < printable.size(); ++index)
            {
                const auto byte = static_cast<std::uint8_t>(printable[index]);

                if (byte < 0x20 || byte == 0x7F)
                {
                    printable[index] = ' ';
                }
                else if (byte >= 0x80 && byte < 0xA0 && index > 0 && printable[index - 1] == '\xC2')
                {
                    printable.replace(index - 1, 2, 2, ' ');
                }
            }

            return printable;
        }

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
                const API::Bridge::Handle playerID = sender->GetID();
                const std::string_view playerName = sender->GetName();

                std::ignore = std::printf(
                    "%.*s with the ID %" PRId64 " wrote: %s\n", static_cast<int>(playerName.size()), playerName.data(),
                    std::bit_cast<std::int64_t>(playerID.value),
                    MakePrintable(Server::Strings::ServerString::Read(message)).c_str()
                );
                std::ignore = std::fflush(stdout);
            }

            return result;
        }
    }

    Server::Hooks::Hook ChatSendAfterEvent::GetHook()
    {
        return {Server::Versions::ServerLayout::PlayerEventFunction, &OnPlayerEvent, &original};
    }
}