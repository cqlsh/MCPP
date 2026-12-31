// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Server/Scanning/AnchorSearch.hpp"

#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <span>

#include <Windows.h>
#include <immintrin.h>

namespace MCPP::Bedrock::Server::Scanning
{
    namespace
    {
        [[gnu::target("avx2")]] __m256i FindByte(const std::uint8_t* code, std::uint8_t value)
        {
            const __m256i block = _mm256_loadu_si256(std::bit_cast<const __m256i*>(code));

            return _mm256_cmpeq_epi8(block, _mm256_set1_epi8(std::bit_cast<char>(value)));
        }

        [[gnu::target("avx2")]] std::size_t SkipBlocks(
            std::span<const std::uint8_t> code, std::size_t start, std::size_t end, const Anchors& anchors
        )
        {
            const std::uint8_t* const rarest = code.data() + anchors.rarest.offset;
            const std::uint8_t* const second = code.data() + anchors.second.offset;

            for (; end - start >= sizeof(__m256i); start += sizeof(__m256i))
            {
                const __m256i hits = _mm256_and_si256(
                    FindByte(rarest + start, anchors.rarest.value), FindByte(second + start, anchors.second.value)
                );

                const auto mask = std::bit_cast<std::uint32_t>(_mm256_movemask_epi8(hits));

                if (mask != 0)
                {
                    return start + std::countr_zero(mask);
                }
            }

            return start;
        }
    }

    std::size_t AnchorSearch::FindNext(
        std::span<const std::uint8_t> code, std::size_t start, std::size_t end, const Anchors& anchors
    )
    {
        static const bool HasAvx2 = IsProcessorFeaturePresent(PF_AVX2_INSTRUCTIONS_AVAILABLE) != FALSE;

        if (HasAvx2)
        {
            start = SkipBlocks(code, start, end, anchors);
        }

        const std::uint8_t* const rarest = code.data() + anchors.rarest.offset;
        const void* const hit = std::memchr(rarest + start, anchors.rarest.value, end - start);

        return hit == nullptr ? end : static_cast<const std::uint8_t*>(hit) - rarest;
    }
}