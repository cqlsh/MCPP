// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Events/Players/PlayerAfterEvents.hpp"

#include <bit>
#include <cstdint>

#include "MCPP.Bedrock/Events/Blocks/PlayerBreakBlockAfterEvent.hpp"
#include "MCPP.Bedrock/Events/Players/PlayerDimensionChangeAfterEvent.hpp"
#include "MCPP.Bedrock/Events/Players/PlayerSpawnAfterEvent.hpp"
#include "MCPP.Bedrock/Server/Hooks/Hook.hpp"
#include "MCPP.Bedrock/Server/Versions/ServerLayout.hpp"

namespace MCPP::Bedrock::Events::Players
{
    namespace
    {
        enum class EventKind : std::uint8_t
        {
            BreakBlock = 6,
            InitialSpawn = 16,
            Respawn = 24,
            DimensionChange = 30
        };

        std::uintptr_t (*original)(std::uintptr_t, std::uintptr_t, std::uintptr_t) = nullptr;

        std::uintptr_t OnPlayerAfterEvent(std::uintptr_t coordinator, std::uintptr_t handler, std::uintptr_t event)
        {
            using Server::Versions::ServerLayout;

            const std::uintptr_t result = original(coordinator, handler, event);
            const std::uintptr_t message = *std::bit_cast<const std::uintptr_t*>(event);

            switch (*std::bit_cast<const EventKind*>(event + ServerLayout::PlayerAfterEventKindOffset))
            {
            case EventKind::BreakBlock:
                Blocks::PlayerBreakBlockAfterEvent::Report(message);
                break;
            case EventKind::InitialSpawn:
                PlayerSpawnAfterEvent::Report(message, true);
                break;
            case EventKind::Respawn:
                PlayerSpawnAfterEvent::Report(message, false);
                break;
            case EventKind::DimensionChange:
                PlayerDimensionChangeAfterEvent::Report(message);
                break;
            default:
                break;
            }

            return result;
        }
    }

    Server::Hooks::Hook PlayerAfterEvents::GetHook()
    {
        return {Server::Versions::ServerLayout::PlayerAfterEventFunction, &OnPlayerAfterEvent, &original};
    }
}