// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Server/Hooks/HookInstaller.hpp"

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <optional>
#include <ranges>
#include <span>
#include <vector>

#include "MCPP.Bedrock/Server/Hooks/CodeMemory.hpp"
#include "MCPP.Bedrock/Server/Hooks/Hook.hpp"
#include "MCPP.Bedrock/Server/Hooks/HookTarget.hpp"
#include "MCPP.Bedrock/Server/Hooks/ServerFunction.hpp"
#include "MCPP.Bedrock/Server/Scanning/Pattern.hpp"
#include "MCPP.Bedrock/Server/Scanning/Scanner.hpp"
#include "MCPP.Bedrock/Server/Scanning/ServerCode.hpp"

namespace MCPP::Bedrock::Server::Hooks
{
    namespace
    {
        using FarJump = std::array<std::uint8_t, 14>;
        using NearJump = std::array<std::uint8_t, HookTarget::JumpSize>;

        FarJump CreateFarJump(std::uintptr_t destination)
        {
            FarJump jump{0xFF, 0x25};
            std::memcpy(&jump[6], &destination, sizeof(destination));

            return jump;
        }

        NearJump CreateNearJump(std::uintptr_t source, std::uintptr_t destination)
        {
            NearJump jump{0xE9};
            const auto distance = static_cast<std::int32_t>(destination - source - jump.size());
            std::memcpy(&jump[1], &distance, sizeof(distance));

            return jump;
        }
    }

    bool HookInstaller::Install(std::span<const Hook> hooks, std::span<const ServerFunction> functions)
    {
        std::vector<Scanning::Pattern> patterns;
        patterns.reserve(hooks.size() + functions.size());

        for (const Hook& hook : hooks)
        {
            patterns.push_back(hook.target.GetPattern());
        }

        for (const ServerFunction& function : functions)
        {
            patterns.push_back(function.pattern);
        }

        const std::span<const std::uint8_t> code = Scanning::ServerCode::Get();
        const std::vector<std::optional<std::size_t>> offsets = Scanning::Scanner::Find(code, patterns);

        for (const auto& [function, offset] : std::views::zip(functions, offsets | std::views::drop(hooks.size())))
        {
            if (!offset.has_value())
            {
                return false;
            }

            const auto address = std::bit_cast<std::uintptr_t>(&code[*offset]);
            std::memcpy(function.pointer, &address, sizeof(address));
        }

        std::vector<std::uintptr_t> hookedFunctions;
        std::vector<std::uint8_t> jumps;

        for (const auto& [hook, offset] : std::views::zip(hooks, offsets))
        {
            if (!offset.has_value())
            {
                return false;
            }

            const std::span<const std::uint8_t> prologue = code.subspan(*offset, hook.target.GetPrologueSize());
            const auto function = std::bit_cast<std::uintptr_t>(prologue.data());
            const FarJump toReplacement = CreateFarJump(hook.replacement);
            const FarJump toFunction = CreateFarJump(function + prologue.size());

            hookedFunctions.push_back(function);
            jumps.insert(jumps.end(), toReplacement.begin(), toReplacement.end());
            jumps.insert(jumps.end(), prologue.begin(), prologue.end());
            jumps.insert(jumps.end(), toFunction.begin(), toFunction.end());
        }

        std::uintptr_t address = CodeMemory::AllocateBelow(std::bit_cast<std::uintptr_t>(code.data()), jumps);

        if (address == 0)
        {
            return false;
        }

        for (const auto& [hook, function] : std::views::zip(hooks, hookedFunctions))
        {
            const std::uintptr_t original = address + sizeof(FarJump);
            std::memcpy(hook.original, &original, sizeof(original));

            if (!CodeMemory::Write(function, CreateNearJump(function, address)))
            {
                return false;
            }

            address = original + hook.target.GetPrologueSize() + sizeof(FarJump);
        }

        return true;
    }
}