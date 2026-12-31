// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#pragma once

#include <cstddef>
#include <string_view>

#include "MCPP.Bedrock/Server/Scanning/Pattern.hpp"

namespace MCPP::Bedrock::Server::Hooks
{
    class HookTarget
    {
    public:
        static constexpr std::size_t JumpSize = 5;

        explicit consteval HookTarget(std::string_view pattern, std::size_t prologueSize)
            : m_pattern(pattern), m_prologueSize(prologueSize)
        {
            if (prologueSize < JumpSize || prologueSize > m_pattern.GetSize())
            {
                PrologueIsInvalid();
            }

            for (std::size_t index = 0; index < prologueSize; ++index)
            {
                if (!m_pattern.GetByte(index).has_value())
                {
                    PrologueIsInvalid();
                }
            }
        }

        constexpr const Scanning::Pattern& GetPattern() const
        {
            return m_pattern;
        }

        constexpr std::size_t GetPrologueSize() const
        {
            return m_prologueSize;
        }

    private:
        static void PrologueIsInvalid();

        Scanning::Pattern m_pattern;
        std::size_t m_prologueSize = 0;
    };
}