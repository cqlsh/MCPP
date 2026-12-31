// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#pragma once

#include <algorithm>
#include <array>
#include <charconv>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <ranges>
#include <span>
#include <string_view>

namespace MCPP::Bedrock::Server::Scanning
{
    class Pattern
    {
    public:
        explicit consteval Pattern(std::string_view text)
        {
            for (const auto part : std::views::split(text, ' '))
            {
                const std::string_view token{part};

                if (m_size == Capacity || token.size() != 2)
                {
                    PatternIsInvalid();
                }

                if (token != "??")
                {
                    const char* const start = token.data();
                    const char* const end = start + token.size();

                    if (std::from_chars(start, end, m_values[m_size], 16).ptr != end)
                    {
                        PatternIsInvalid();
                    }

                    m_masks[m_size] = 0xFF;
                }

                ++m_size;
            }

            if (!std::ranges::contains(m_masks, 0xFF))
            {
                PatternIsInvalid();
            }
        }

        constexpr std::size_t GetSize() const
        {
            return m_size;
        }

        constexpr std::optional<std::uint8_t> GetByte(std::size_t index) const
        {
            return m_masks[index] == 0 ? std::nullopt : std::optional{m_values[index]};
        }

        constexpr bool Matches(std::span<const std::uint8_t> code) const
        {
            if (code.size() < m_size)
            {
                return false;
            }

            for (std::size_t index = 0; index < m_size; ++index)
            {
                if ((code[index] & m_masks[index]) != m_values[index])
                {
                    return false;
                }
            }

            return true;
        }

    private:
        static constexpr std::size_t Capacity = 64;

        static void PatternIsInvalid();

        std::array<std::uint8_t, Capacity> m_values{};
        std::array<std::uint8_t, Capacity> m_masks{};
        std::size_t m_size = 0;
    };
}