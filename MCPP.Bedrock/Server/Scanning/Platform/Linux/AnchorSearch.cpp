// Copyright (c) cqlsh and bocktnicht-cmd
// Licensed under the MC++ License. See LICENSE in the repository root.

#include "MCPP.Bedrock/Server/Scanning/AnchorSearch.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <span>

namespace MCPP::Bedrock::Server::Scanning
{
    std::size_t AnchorSearch::FindNext(
        std::span<const std::uint8_t> code, std::size_t start, std::size_t end, const Anchors& anchors
    )
    {
        const std::uint8_t* const rarest = code.data() + anchors.rarest.offset;
        const void* const hit = std::memchr(rarest + start, anchors.rarest.value, end - start);

        return hit == nullptr ? end : static_cast<const std::uint8_t*>(hit) - rarest;
    }
}