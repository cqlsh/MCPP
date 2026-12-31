// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Server/Scanning/Scanner.hpp"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <ranges>
#include <span>
#include <vector>

#include "MCPP.Bedrock/Server/Scanning/AnchorSearch.hpp"
#include "MCPP.Bedrock/Server/Scanning/Pattern.hpp"

namespace MCPP::Bedrock::Server::Scanning
{
    namespace
    {
        constexpr std::size_t BlockSize = 0x10000;
        constexpr std::size_t SampleDistance = 1009;

        using ByteCounts = std::array<std::size_t, 256>;

        struct Search
        {
            const Pattern* pattern = nullptr;
            Anchors anchors;
            std::size_t position = 0;
            std::size_t matches = 0;
            std::size_t offset = 0;
        };

        ByteCounts CountBytes(std::span<const std::uint8_t> code)
        {
            ByteCounts counts{};

            for (std::size_t offset = 0; offset < code.size(); offset += SampleDistance)
            {
                ++counts[code[offset]];
            }

            return counts;
        }

        Anchors ChooseAnchors(const Pattern& pattern, const ByteCounts& counts)
        {
            std::vector<Anchor> known;

            for (std::size_t offset = 0; offset < pattern.GetSize(); ++offset)
            {
                if (const std::optional<std::uint8_t> value = pattern.GetByte(offset); value.has_value())
                {
                    known.push_back({.offset = offset, .value = *value});
                }
            }

            std::ranges::sort(known, {}, [&counts](const Anchor& anchor) { return counts[anchor.value]; });

            return {.rarest = known.front(), .second = known[known.size() > 1 ? 1 : 0]};
        }

        void Continue(Search& search, std::span<const std::uint8_t> code, std::size_t end)
        {
            while (search.position < end && search.matches < 2)
            {
                search.position = AnchorSearch::FindNext(code, search.position, end, search.anchors);

                if (search.position == end)
                {
                    return;
                }

                if (search.pattern->Matches(code.subspan(search.position)))
                {
                    search.offset = search.position;
                    ++search.matches;
                }

                ++search.position;
            }
        }
    }

    std::vector<std::optional<std::size_t>> Scanner::Find(
        std::span<const std::uint8_t> code, std::span<const Pattern> patterns
    )
    {
        const ByteCounts counts = CountBytes(code);
        std::vector<Search> searches;

        for (const Pattern& pattern : patterns)
        {
            searches.push_back({.pattern = &pattern, .anchors = ChooseAnchors(pattern, counts)});
        }

        for (std::size_t block = 0; block < code.size(); block += BlockSize)
        {
            for (Search& search : searches)
            {
                const std::size_t size = search.pattern->GetSize();
                const std::size_t starts = code.size() < size ? 0 : code.size() - size + 1;

                Continue(search, code, std::min(block + BlockSize, starts));
            }
        }

        const auto getOffset = [](const Search& search)
        {
            return search.matches == 1 ? std::optional{search.offset} : std::nullopt;
        };

        return searches | std::views::transform(getOffset) | std::ranges::to<std::vector>();
    }
}